--- codex-rs/tui/src/app/right_click_paste.rs.orig
+++ codex-rs/tui/src/app/right_click_paste.rs
@@ -32,7 +32,7 @@
 impl PasteEnvironment {
     pub(crate) fn detect() -> Self {
         Self {
-            platform_default: cfg!(any(target_os = "windows", target_os = "linux")),
+            platform_default: cfg!(any(target_os = "windows", target_os = "linux", target_os = "freebsd")),
             ssh: crate::terminal_capabilities::is_ssh_session(),
             wsl: crate::terminal_capabilities::is_wsl_session(),
             owner: crate::terminal_capabilities::paste_owner(),
