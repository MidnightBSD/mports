--- src/mongo/util/version_constants_gen.py.orig
+++ src/mongo/util/version_constants_gen.py
@@ -17,7 +17,7 @@
     running_os = os.sys.platform
     if running_os.startswith("linux"):
         running_os = "linux"
-    elif running_os.startswith("freebsd"):
+    elif running_os.startswith(("freebsd", "midnightbsd")):
         running_os = "freebsd"
     elif running_os.startswith("openbsd"):
         running_os = "openbsd"
