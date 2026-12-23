--- tclKqueueNotfy.c.orig
+++ tclKqueueNotfy.c
@@ -35,6 +35,7 @@
 				 * handler for. */
     int mask;			/* Mask of desired events: TCL_READABLE,
 				 * etc. */
+    int alwaysReady;		/* Whether this handler uses the ready list. */
     int readyMask;		/* Mask of events that have been seen since
 				 * the last time file handlers were invoked
 				 * for this file. */
@@ -111,6 +112,30 @@
  * Forward declarations of internal functions.
  */
 
+#ifdef __MidnightBSD__
+/* The null and zero devices do not implement kqueue filters here. */
+static int
+IsAlwaysReadySpecialDevice(const Tcl_StatBuf *fdStat)
+{
+    Tcl_StatBuf deviceStat;
+    const char *devices[] = {"/dev/null", "/dev/zero"};
+    size_t i;
+
+    if (!S_ISCHR(fdStat->st_mode)) {
+        return 0;
+    }
+    for (i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
+        if (TclOSstat(devices[i], &deviceStat) == 0
+                && S_ISCHR(deviceStat.st_mode)
+                && fdStat->st_dev == deviceStat.st_dev
+                && fdStat->st_rdev == deviceStat.st_rdev) {
+            return 1;
+        }
+    }
+    return 0;
+}
+#endif
+
 static void		PlatformEventsControl(FileHandler *filePtr,
 			    ThreadSpecificData *tsdPtr, int op, int isNew);
 static int		PlatformEventsTranslate(struct kevent *eventPtr);
@@ -185,9 +210,16 @@
 
     if (TclOSfstat(filePtr->fd, &fdStat) == -1) {
 	Tcl_Panic("fstat: %s", strerror(errno));
-    } else if ((fdStat.st_mode & S_IFMT) == S_IFREG
-	    || (fdStat.st_mode & S_IFMT) == S_IFDIR
-	    || (fdStat.st_mode & S_IFMT) == S_IFLNK) {
+    }
+    if (isNew) {
+	filePtr->alwaysReady = (fdStat.st_mode & S_IFMT) == S_IFREG
+		|| (fdStat.st_mode & S_IFMT) == S_IFDIR
+		|| (fdStat.st_mode & S_IFMT) == S_IFLNK;
+#ifdef __MidnightBSD__
+	filePtr->alwaysReady |= IsAlwaysReadySpecialDevice(&fdStat);
+#endif
+    }
+    if (filePtr->alwaysReady) {
 	switch (op) {
 	case EV_ADD:
 	    if (isNew) {
