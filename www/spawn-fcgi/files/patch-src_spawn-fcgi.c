--- src/spawn-fcgi.c.orig
+++ src/spawn-fcgi.c
@@ -8,6 +8,7 @@
 #include <sys/time.h>
 #include <sys/stat.h>
 
+#include <stddef.h>
 #include <stdlib.h>
 #include <string.h>
 #include <errno.h>
@@ -94,12 +95,10 @@ static int bind_socket(const char *addr, unsigned short port, const char *unixso
 		if (strlen(unixsocket) > sizeof(fcgi_addr_un.sun_path) - 1) return -1;
 		strcpy(fcgi_addr_un.sun_path, unixsocket);
 
-#ifdef SUN_LEN
-		servlen = SUN_LEN(&fcgi_addr_un);
-#else
-		/* stevens says: */
-		servlen = strlen(fcgi_addr_un.sun_path) + sizeof(fcgi_addr_un.sun_family);
-#endif
+		/* don't rely on SUN_LEN (hidden on BSD with _XOPEN_SOURCE) or on
+		 * sun_path following sun_family directly (BSD has sun_len first) */
+		servlen = offsetof(struct sockaddr_un, sun_path) + strlen(fcgi_addr_un.sun_path);
+
 		socket_type = AF_UNIX;
 		fcgi_addr = (struct sockaddr *) &fcgi_addr_un;
 
