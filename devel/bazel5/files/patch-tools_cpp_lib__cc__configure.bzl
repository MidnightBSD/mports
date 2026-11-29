--- tools/cpp/lib_cc_configure.bzl.orig
+++ tools/cpp/lib_cc_configure.bzl
@@ -184,7 +184,7 @@
     if os_name.startswith("mac os"):
         # Check if we are on x86_64 or arm64 and return the corresponding cpu value.
         return "darwin" + ("_arm64" if arch == "aarch64" else "")
-    if os_name.find("freebsd") != -1:
+    if os_name.find("freebsd") != -1 or os_name.find("midnightbsd") != -1:
         return "freebsd"
     if os_name.find("openbsd") != -1:
         return "openbsd"
