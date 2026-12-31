--- examples/client/common.c.orig	2026-12-30 00:00:00 UTC
+++ examples/client/common.c
@@ -54,6 +54,7 @@
     #ifdef USE_WINDOWS_API
         #include <ws2tcpip.h>
     #else
+        #include <sys/socket.h>
         #include <arpa/inet.h>
     #endif
 #endif
