--- third_party/libwebrtc/modules/desktop_capture/desktop_capturer.h.orig	2026-12-05 11:55:00 UTC
+++ third_party/libwebrtc/modules/desktop_capture/desktop_capturer.h
@@ -11,6 +11,10 @@
 #ifndef MODULES_DESKTOP_CAPTURE_DESKTOP_CAPTURER_H_
 #define MODULES_DESKTOP_CAPTURE_DESKTOP_CAPTURER_H_
 
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+#endif
+
 #include <cstddef>
 #include <cstdint>
 #include <memory>
