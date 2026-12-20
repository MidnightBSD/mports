--- bin/vinyltest/vtest2/src/vtc_tls.c.orig
+++ bin/vinyltest/vtest2/src/vtc_tls.c
@@ -6,6 +6,7 @@
  */
 
 #include "config.h"
+#include <sys/socket.h>
 
 #include <openssl/bio.h>
 #include <poll.h>
