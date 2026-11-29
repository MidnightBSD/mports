--- src/main/java/com/google/devtools/build/lib/util/OS.java.orig
+++ src/main/java/com/google/devtools/build/lib/util/OS.java
@@ -74,6 +74,11 @@
       return OS.UNKNOWN;
     }
 
+    // MidnightBSD is FreeBSD-derived; treat it as FreeBSD.
+    if (osName.startsWith("MidnightBSD")) {
+      return OS.FREEBSD;
+    }
+
     for (OS os : OS.values()) {
       // Windows have many names, all starting with "Windows".
       if (osName.startsWith(os.detectionName)) {
