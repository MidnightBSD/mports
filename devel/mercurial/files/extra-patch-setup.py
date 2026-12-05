--- setup.py.orig	2026-12-04 00:00:00 UTC
+++ setup.py
@@ -270,6 +270,7 @@
             raise DistutilsExecError("failed to build translations")
 
     def _run(self):
+        return False
         try:
             from shutil import which as find_executable
         except ImportError:
