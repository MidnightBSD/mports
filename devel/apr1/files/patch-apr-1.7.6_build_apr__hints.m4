--- apr-1.7.6/build/apr_hints.m4.orig
+++ apr-1.7.6/build/apr_hints.m4
@@ -163,4 +163,9 @@
         # prevent use of KQueue before FreeBSD 4.8
-        if test $os_version -lt "480000"; then
-          APR_SETIFNULL(ac_cv_func_kqueue, no)
-        fi
+        case $host in
+          *-midnightbsd-*) ;; # Probe kqueue on MidnightBSD.
+          *)
+            if test $os_version -lt "480000"; then
+              APR_SETIFNULL(ac_cv_func_kqueue, no)
+            fi
+            ;;
+        esac
