--- lib/tls/mbedtls/wrapper/platform/ssl_pm.c.orig
+++ lib/tls/mbedtls/wrapper/platform/ssl_pm.c
@@ -353,7 +353,7 @@
         return 1; /* openssl successful */
     }
 
-    if (errno == 11) {
+    if (errno == EAGAIN) {
 	    lwsl_info("%s: ambiguous EAGAIN taken as WANT_READ\n", __func__);
 	    ssl->err = ret == MBEDTLS_ERR_SSL_WANT_READ;
 
