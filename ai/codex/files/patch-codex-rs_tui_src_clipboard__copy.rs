--- codex-rs/tui/src/clipboard_copy.rs.orig
+++ codex-rs/tui/src/clipboard_copy.rs
@@ -145,12 +145,12 @@
 /// X11 and some Wayland compositors rely on the owning process to serve the
 /// clipboard contents. Keep the lease on the worker so it outlives the copy UI.
 pub(crate) struct ClipboardLease {
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
     _clipboard: Option<arboard::Clipboard>,
 }
 
 impl ClipboardLease {
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
     fn native(clipboard: arboard::Clipboard) -> Self {
         Self {
             _clipboard: Some(clipboard),
@@ -160,7 +160,7 @@
     #[cfg(test)]
     pub(crate) fn test() -> Self {
         Self {
-            #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+            #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
             _clipboard: None,
         }
     }
@@ -288,11 +288,11 @@
         None => clipboard.set_text(text),
     }
     .map_err(|e| format!("failed to set clipboard text: {e}"))?;
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
     {
         Ok(Some(ClipboardLease::native(clipboard)))
     }
-    #[cfg(not(any(target_os = "linux", target_os = "openbsd")))]
+    #[cfg(not(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd")))]
     {
         Ok(None)
     }
