--- src/util/os_misc.c.orig
+++ src/util/os_misc.c
@@ -451,7 +451,13 @@
       return false;
 
    /* static login.conf limit */
+#if DETECT_OS_FREEBSD
+   /* FreeBSD's RLIMIT_DATA only bounds brk(2), not mmap(2), and is often
+    * small (e.g. inherited from a 32-bit Linux parent); use RLIMIT_AS. */
+   if (getrlimit(RLIMIT_AS, &rl) == -1)
+#else
    if (getrlimit(RLIMIT_DATA, &rl) == -1)
+#endif
       return false;
 
    *size = MIN2(mem_available, rl.rlim_cur);
