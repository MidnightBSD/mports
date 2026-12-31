--- talpid-platform-metadata/src/freebsd.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-platform-metadata/src/freebsd.rs
@@ -0,0 +1,22 @@
+use crate::command::command_stdout_lossy;
+
+pub fn version() -> String {
+    format!("MidnightBSD {}", release(&["-u"]))
+}
+
+pub fn short_version() -> String {
+    let release = release(&["-u"]);
+    // Only include the version, for example "4.1"
+    format!("MidnightBSD {}", release.split('-').next().unwrap_or(&release))
+}
+
+pub fn extra_metadata() -> impl Iterator<Item = (String, String)> {
+    [("kernel".to_owned(), release(&["-k"]))].into_iter()
+}
+
+fn release(args: &[&str]) -> String {
+    command_stdout_lossy("/bin/midnightbsd-version", args)
+        .ok()
+        .filter(|version| !version.is_empty())
+        .unwrap_or_else(|| "[Failed to detect version]".to_owned())
+}
