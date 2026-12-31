--- programs/sndfile-play.c.orig
+++ programs/sndfile-play.c
@@ -32,7 +32,8 @@
 
 /* - struct timeval in <sys/time.h>, which ALSA otherwise defines itself
  */
-#ifndef _XOPEN_SOURCE
+/* _XOPEN_SOURCE hides the BSD types which <sys/soundcard.h> needs. */
+#if !defined (_XOPEN_SOURCE) && !defined (__FreeBSD__)
 #define _XOPEN_SOURCE 700
 #endif
 
