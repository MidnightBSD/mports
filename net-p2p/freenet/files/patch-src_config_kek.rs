--- src/config/kek.rs.orig
+++ src/config/kek.rs
@@ -201,10 +201,10 @@
     /// with `linux-native` or `sync-secret-service`; an explicit error
     /// here is far better than a silent mock.
     pub fn new() -> Result<Self, KekError> {
-        #[cfg(target_os = "linux")]
+        #[cfg(not(any(target_os = "macos", target_os = "windows")))]
         {
             Err(KekError::Keyring(
-                "keyring backend not supported on Linux in this build (the workspace ships \
+                "keyring backend not supported on this platform in this build (the workspace ships \
                  `keyring` without `linux-native`/`sync-secret-service` to avoid the libdbus \
                  build dep; the crate would fall back to an in-process mock that orphans the \
                  KEK on process exit). Use `--backend systemd` (LoadCredentialEncrypted=...) \
@@ -212,7 +212,7 @@
                     .to_string(),
             ))
         }
-        #[cfg(not(target_os = "linux"))]
+        #[cfg(any(target_os = "macos", target_os = "windows"))]
         {
             let entry = keyring::Entry::new(KEYRING_SERVICE, KEYRING_USER)
                 .map_err(|e| KekError::Keyring(format!("Entry::new failed: {e}")))?;
