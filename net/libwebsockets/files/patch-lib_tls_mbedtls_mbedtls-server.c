--- lib/tls/mbedtls/mbedtls-server.c.orig
+++ lib/tls/mbedtls/mbedtls-server.c
@@ -309,7 +309,7 @@
 		    lws_wsi_tag(wsi), m, errno);
 
 	// mbedtls wrapper only
-	if (m == SSL_ERROR_SYSCALL && errno == 11)
+	if (m == SSL_ERROR_SYSCALL && errno == EAGAIN)
 		return LWS_SSL_CAPABLE_MORE_SERVICE_READ;
 
 #if defined(__APPLE__)
