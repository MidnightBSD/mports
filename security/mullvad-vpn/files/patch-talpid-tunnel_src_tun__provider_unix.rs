--- talpid-tunnel/src/tun_provider/unix.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-tunnel/src/tun_provider/unix.rs
@@ -1,5 +1,6 @@ use std::os::fd::{AsRawFd, RawFd};
 use std::net::IpAddr;
 use std::os::fd::{AsRawFd, RawFd};
+#[cfg(not(target_os = "freebsd"))]
 use std::process::Command;
 
 use std::ops::Deref;
@@ -19,6 +20,16 @@ pub enum Error {
     #[error("Failed to set IPv6 address")]
     SetIpv6(#[source] std::io::Error),
 
+    /// Failed to create a tunnel interface
+    #[cfg(target_os = "freebsd")]
+    #[error("Failed to create a tunnel interface")]
+    CreateInterface(#[source] std::io::Error),
+
+    /// Failed to set IPv4 address using ifconfig(8)
+    #[cfg(target_os = "freebsd")]
+    #[error("Failed to set IPv4 address")]
+    Ifconfig(#[source] std::io::Error),
+
     /// Unable to open a tunnel device
     #[error("Unable to open a tunnel device")]
     CreateDevice(#[source] tun::Error),
@@ -38,7 +49,12 @@ impl UnixTunProvider {
 }
 
 impl UnixTunProvider {
-    pub const fn new(config: TunConfig) -> Self {
+    pub fn new(config: TunConfig) -> Self {
+        // Remove interfaces left behind by a daemon that was killed. This has to happen before the
+        // first tunnel is opened, while none of them are in use by this process.
+        #[cfg(target_os = "freebsd")]
+        freebsd::remove_stale_interfaces();
+
         UnixTunProvider { config }
     }
 
@@ -57,6 +73,14 @@ impl UnixTunProvider {
                 // Routing is managed by the tunnel state machine
                 cfg.enable_routing(false);
             });
+            #[cfg(target_os = "freebsd")]
+            {
+                // Create a new interface instead of opening the first one that is not in use,
+                // which may belong to another program.
+                let interface = freebsd::Interface::create().map_err(Error::CreateInterface)?;
+                builder.config.tun_name(interface.name());
+                builder.interface = Some(interface);
+            }
             #[cfg(target_os = "linux")]
             {
                 if self.config.packet_information {
@@ -116,12 +140,22 @@ pub struct TunnelDeviceBuilder {
 #[derive(Default)]
 pub struct TunnelDeviceBuilder {
     pub(crate) config: tun::Configuration,
+    /// Destroyed again unless it is handed over to the device.
+    #[cfg(target_os = "freebsd")]
+    interface: Option<freebsd::Interface>,
 }
 
 impl TunnelDeviceBuilder {
     /// Create a [`TunnelDevice`] from this builder.
     pub fn create(self) -> Result<TunnelDevice, Error> {
-        let dev = tun::create_as_async(&self.config).map_err(Error::CreateDevice)?;
+        #[cfg_attr(not(target_os = "freebsd"), expect(unused_mut))]
+        let mut dev = tun::create_as_async(&self.config).map_err(Error::CreateDevice)?;
+        // Destroy the interface as soon as the device is closed. The device is moved into the
+        // WireGuard implementation, so it has to own the interface.
+        #[cfg(target_os = "freebsd")]
+        if let Some(interface) = self.interface {
+            dev.set_close_guard(Box::new(interface));
+        }
         Ok(TunnelDevice { dev })
     }
 
@@ -161,7 +195,16 @@ impl TunnelDevice {
 impl TunnelDevice {
     pub(crate) fn set_ip(&mut self, ip: IpAddr) -> Result<(), Error> {
         match ip {
+            // NOTE: `Device::set_address` can only change an existing address on FreeBSD.
+            #[cfg(target_os = "freebsd")]
             IpAddr::V4(ipv4) => {
+                let ipv4 = ipv4.to_string();
+                freebsd::ifconfig(&[&self.get_name()?, "inet", &format!("{ipv4}/32"), &ipv4])
+                    .map_err(Error::Ifconfig)?;
+            }
+
+            #[cfg(not(target_os = "freebsd"))]
+            IpAddr::V4(ipv4) => {
                 self.dev.set_address(ipv4.into()).map_err(Error::SetIpv4)?;
             }
 
@@ -178,6 +221,18 @@ impl TunnelDevice {
                     .args([&device, "inet6", &ipv6, "alias"])
                     .output()
                     .map_err(Error::SetIpv6)?;
+                #[cfg(target_os = "freebsd")]
+                freebsd::ifconfig(&[
+                    &device,
+                    "inet6",
+                    &ipv6,
+                    "prefixlen",
+                    "128",
+                    "-ifdisabled",
+                    "no_dad",
+                    "alias",
+                ])
+                .map_err(Error::SetIpv6)?;
                 // ip -6 addr add <ipv6 address> dev <device>
                 #[cfg(target_os = "linux")]
                 Command::new("ip")
@@ -201,3 +256,197 @@ impl TunnelDevice {
         self.dev
     }
 }
+
+#[cfg(target_os = "freebsd")]
+mod freebsd {
+    //! Lifetime of the tunnel interfaces.
+    //!
+    //! MidnightBSD has no `TUNSTRANSIENT`, so an interface outlives the descriptor that was opened
+    //! on it. Every interface is therefore destroyed by [`Interface`] after the device is closed.
+    //! If the process is killed, [`remove_stale_interfaces`] does it at the next start. Only
+    //! interfaces in [`GROUP`], which is assigned when they are created, are considered.
+
+    use nix::libc;
+    use std::{
+        io,
+        os::fd::{AsRawFd, FromRawFd, OwnedFd},
+        process::{self, Command, Output},
+    };
+
+    const IFCONFIG_CMD: &str = "/sbin/ifconfig";
+
+    /// Interface group of the interfaces that were created by this program.
+    const GROUP: &str = "mullvad-vpn";
+
+    // `SIOCIFDESTROY` from `sys/sockio.h`
+    nix::ioctl_write_ptr!(siocifdestroy, b'i', 121, libc::ifreq);
+
+    fn run_ifconfig(args: &[&str]) -> io::Result<Output> {
+        Command::new(IFCONFIG_CMD)
+            .args(args)
+            .env("LC_ALL", "C")
+            .output()
+    }
+
+    fn failure(output: &Output) -> io::Error {
+        io::Error::other(String::from_utf8_lossy(&output.stderr).trim().to_owned())
+    }
+
+    /// Run ifconfig(8) and return its output.
+    pub fn ifconfig(args: &[&str]) -> io::Result<String> {
+        let output = run_ifconfig(args)?;
+        if !output.status.success() {
+            return Err(failure(&output));
+        }
+        Ok(String::from_utf8_lossy(&output.stdout).trim().to_owned())
+    }
+
+    /// A tunnel interface owned by this process. It is destroyed when this is dropped, which must
+    /// not happen while this process has its device open.
+    pub struct Interface(String);
+
+    impl Interface {
+        pub fn create() -> io::Result<Self> {
+            let output = run_ifconfig(&["tun", "create", "group", GROUP])?;
+            let name = String::from_utf8_lossy(&output.stdout).trim().to_owned();
+            // The name is printed even if the interface could not be added to the group. In that
+            // case, dropping `interface` destroys it again.
+            let interface = is_tun_name(&name).then(|| Interface(name));
+            match interface {
+                Some(interface) if output.status.success() => Ok(interface),
+                _ => Err(failure(&output)),
+            }
+        }
+
+        pub fn name(&self) -> &str {
+            &self.0
+        }
+    }
+
+    impl Drop for Interface {
+        fn drop(&mut self) {
+            release(&self.0);
+        }
+    }
+
+    /// Destroy the interfaces of an earlier run that did not exit properly.
+    pub fn remove_stale_interfaces() {
+        match ifconfig(&["-g", GROUP]) {
+            Ok(names) => {
+                for name in names.split_whitespace().filter(|name| is_tun_name(name)) {
+                    log::info!("Removing stale tunnel interface {name}");
+                    release(name);
+                }
+            }
+            Err(error) => log::warn!("Failed to list stale tunnel interfaces: {error}"),
+        }
+    }
+
+    #[derive(Debug, PartialEq)]
+    enum Release {
+        Destroy,
+        /// Another program opened the interface, so it is not ours any longer.
+        Disown,
+    }
+
+    fn how_to_release(status: &str, own_pid: u32) -> Release {
+        match opener(status) {
+            // A child process that is being spawned holds our descriptors until it calls exec.
+            Some(pid) if pid != own_pid => Release::Disown,
+            _ => Release::Destroy,
+        }
+    }
+
+    /// Destroying an open tun(4) device blocks until it is closed, so look before doing that.
+    fn release(name: &str) {
+        let status = match ifconfig(&[name]) {
+            Ok(status) => status,
+            Err(error) => {
+                log::warn!("Failed to get the status of {name}, keeping it: {error}");
+                return;
+            }
+        };
+        let result = match how_to_release(&status, process::id()) {
+            Release::Destroy => destroy(name),
+            Release::Disown => {
+                log::warn!("{name} is used by another program, keeping it");
+                ifconfig(&[name, "-group", GROUP]).map(drop)
+            }
+        };
+        if let Err(error) = result {
+            log::warn!("Failed to release tunnel interface {name}: {error}");
+        }
+    }
+
+    fn destroy(name: &str) -> io::Result<()> {
+        // SAFETY: No pointers are passed.
+        let socket = unsafe { libc::socket(libc::AF_INET, libc::SOCK_DGRAM | libc::SOCK_CLOEXEC, 0) };
+        if socket < 0 {
+            return Err(io::Error::last_os_error());
+        }
+        // SAFETY: `socket` is a valid descriptor which is not owned by anything else.
+        let socket = unsafe { OwnedFd::from_raw_fd(socket) };
+
+        // SAFETY: All zeros is a valid value of `ifreq`.
+        let mut request: libc::ifreq = unsafe { std::mem::zeroed() };
+        // Keep the terminating nul byte.
+        for (to, from) in request.ifr_name[..libc::IFNAMSIZ - 1]
+            .iter_mut()
+            .zip(name.bytes())
+        {
+            *to = from as libc::c_char;
+        }
+        // SAFETY: `request` is a valid `ifreq`.
+        match unsafe { siocifdestroy(socket.as_raw_fd(), &request) } {
+            // It is gone already.
+            Ok(_) | Err(nix::errno::Errno::ENXIO) => Ok(()),
+            Err(error) => Err(error.into()),
+        }
+    }
+
+    fn is_tun_name(name: &str) -> bool {
+        name.strip_prefix("tun")
+            .is_some_and(|unit| !unit.is_empty() && unit.bytes().all(|b| b.is_ascii_digit()))
+    }
+
+    /// The process that opened the device, as reported by ifconfig(8).
+    fn opener(status: &str) -> Option<u32> {
+        status
+            .lines()
+            .find_map(|line| line.trim().strip_prefix("Opened by PID "))
+            .and_then(|pid| pid.trim().parse().ok())
+    }
+
+    #[cfg(test)]
+    mod test {
+        use super::*;
+
+        const CLOSED: &str = "tun3: flags=8010<POINTOPOINT,MULTICAST> metric 0 mtu 1500\n\
+                              \toptions=80000<LINKSTATE>\n\
+                              \tgroups: tun mullvad-vpn\n\
+                              \tnd6 options=21<PERFORMNUD,AUTO_LINKLOCAL>\n";
+
+        #[test]
+        fn accept_only_tun_names() {
+            assert!(is_tun_name("tun0"));
+            assert!(is_tun_name("tun12"));
+            for name in ["", "tun", "tap0", "tun0a", "em0", "tunnel0", "tun0\ntun1"] {
+                assert!(!is_tun_name(name), "{name:?}");
+            }
+        }
+
+        #[test]
+        fn destroy_closed_interfaces() {
+            assert_eq!(opener(CLOSED), None);
+            assert_eq!(how_to_release(CLOSED, 100), Release::Destroy);
+        }
+
+        #[test]
+        fn keep_interfaces_of_other_programs() {
+            let status = format!("{CLOSED}\tOpened by PID 200\n");
+            assert_eq!(opener(&status), Some(200));
+            assert_eq!(how_to_release(&status, 100), Release::Disown);
+            assert_eq!(how_to_release(&status, 200), Release::Destroy);
+        }
+    }
+}
