--- codex-rs/tui/src/terminal_capabilities.rs.orig
+++ codex-rs/tui/src/terminal_capabilities.rs
@@ -360 +360,13 @@
-#[cfg(not(target_os = "linux"))]
+#[cfg(target_os = "freebsd")]
+pub(crate) fn detect_primary_selection() -> std::sync::Arc<std::sync::atomic::AtomicBool> {
+    use std::sync::atomic::AtomicBool;
+    let available = std::env::var_os("DISPLAY").is_some()
+        && std::env::var_os("WAYLAND_DISPLAY").is_none()
+        && std::env::var_os("WAYLAND_SOCKET").is_none()
+        && !is_ssh_session()
+        && !is_tmux_session()
+        && !matches!(paste_owner(), PasteOwner::Terminal(_));
+    std::sync::Arc::new(AtomicBool::new(available))
+}
+
+#[cfg(not(any(target_os = "linux", target_os = "freebsd")))]
