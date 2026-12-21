--- tools/gn/build/target.py.orig	2026-12-02 00:03:02 UTC
+++ tools/gn/build/target.py
@@ -85,7 +85,7 @@ class Platform(object):
       self._platform = 'aix'
     elif self._platform.startswith('fuchsia'):
       self._platform = 'fuchsia'
-    elif self._platform.startswith('freebsd'):
+    elif self._platform.startswith('freebsd') or self._platform.startswith('midnightbsd'):
       self._platform = 'freebsd'
     elif self._platform.startswith('netbsd'):
       self._platform = 'netbsd'
