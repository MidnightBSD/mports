--- cargo-crates/tun-0.8.14/src/platform/freebsd/device.rs.orig	2026-11-13 13:58:07 UTC
+++ cargo-crates/tun-0.8.14/src/platform/freebsd/device.rs
@@ -47,6 +47,10 @@ pub struct Device {
     pub(crate) tun: Tun,
     ctl: Fd,
     route: Option<Route>,
+    // MidnightBSD has no TUNSTRANSIENT, so the owner removes the interface itself. Fields are
+    // dropped in declaration order: this one has to stay last, since it must not be dropped before
+    // the descriptor in `tun` is closed. Destroying an open tun(4) device blocks forever.
+    on_close: Option<Box<dyn std::any::Any + Send + Sync>>,
 }
 
 impl AsRef<dyn AbstractDevice + 'static> for Device {
@@ -117,13 +121,19 @@ impl Device {
                 }
             };
 
+            // Without this mode, tun(4) only supports IPv4.
+            if let Err(err) = tunsifhead(tun.as_raw_fd(), &1) {
+                return Err(std::io::Error::from(err).into());
+            }
+
             let mtu = config.mtu.unwrap_or(crate::DEFAULT_MTU);
 
             Device {
                 tun_name,
-                tun: Tun::new(tun, mtu, false),
+                tun: Tun::new(tun, mtu, true),
                 ctl,
                 route: None,
+                on_close: None,
             }
         };
 
@@ -175,6 +185,11 @@ impl Device {
 
             Ok(())
         }
+    }
+
+    /// Drop `guard` after the descriptor of the device has been closed.
+    pub fn set_close_guard(&mut self, guard: Box<dyn std::any::Any + Send + Sync>) {
+        self.on_close = Some(guard);
     }
 
     /// Prepare a new request.
@@ -193,6 +208,8 @@ impl Device {
 
     /// Split the interface into a `Reader` and `Writer`.
     pub fn split(self) -> (posix::Reader, posix::Writer) {
+        // The descriptor stays open, see `on_close`.
+        std::mem::forget(self.on_close);
         (self.tun.reader, self.tun.writer)
     }
 
@@ -478,6 +495,8 @@ impl IntoRawFd for Device {
 
 impl IntoRawFd for Device {
     fn into_raw_fd(self) -> RawFd {
+        // The descriptor stays open, see `on_close`.
+        std::mem::forget(self.on_close);
         self.tun.into_raw_fd()
     }
 }
