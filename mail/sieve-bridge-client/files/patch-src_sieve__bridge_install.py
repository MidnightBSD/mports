--- src/sieve_bridge/install.py.orig	2026-07-23 00:00:00 UTC
+++ src/sieve_bridge/install.py
@@ -30,6 +30,6 @@
     if sys.platform == "darwin":
         # Thunderbird's documented per-user path differs from Firefox's.
         return Path.home() / "Library" / "Mozilla" / "NativeMessagingHosts" / filename
-    if sys.platform == "linux":
+    if sys.platform == "linux" or sys.platform.startswith(("freebsd", "midnightbsd")):
         return Path.home() / ".mozilla" / "native-messaging-hosts" / filename
     return _application_dir() / filename
