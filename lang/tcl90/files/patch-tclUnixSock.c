--- tclUnixSock.c.orig
+++ tclUnixSock.c
@@ -77,6 +77,9 @@
     int filehandlers;		/* Caches FileHandlers that get set up while
 				 * an async socket is not yet connected. */
     int connectError;		/* Cache SO_ERROR of async socket. */
+#ifdef __MidnightBSD__
+    int asyncImmediateError;	/* Error from immediate nonblocking connect. */
+#endif
     int cachedBlocking;		/* Cache blocking mode of async socket. */
 };
 
@@ -1413,7 +1416,14 @@
 	    if (ret < 0) {
 		error = errno;
 	    }
-	    if (ret < 0 && errno == EINPROGRESS) {
+	    if (ret < 0 && (errno == EINPROGRESS
+#ifdef __MidnightBSD__
+		    || (async && errno == ECONNREFUSED)
+#endif
+		    )) {
+#ifdef __MidnightBSD__
+		statePtr->asyncImmediateError = (errno == EINPROGRESS) ? 0 : error;
+#endif
 		Tcl_CreateFileHandler(statePtr->fds.fd,
 			TCL_WRITABLE | TCL_EXCEPTION, TcpAsyncCallback,
 			statePtr);
@@ -1434,8 +1444,16 @@
 
 		optlen = sizeof(int);
 
-		getsockopt(statePtr->fds.fd, SOL_SOCKET, SO_ERROR,
-			(char *) &error, &optlen);
+#ifdef __MidnightBSD__
+		if (statePtr->asyncImmediateError != 0) {
+		    error = statePtr->asyncImmediateError;
+		    statePtr->asyncImmediateError = 0;
+		} else
+#endif
+		{
+		    getsockopt(statePtr->fds.fd, SOL_SOCKET, SO_ERROR,
+			    (char *) &error, &optlen);
+		}
 		errno = error;
 	    }
 	    if (error == 0) {
@@ -1445,6 +1463,13 @@
     }
 
   out:
+#ifdef __MidnightBSD__
+    if (async && !async_callback && error == 0
+	    && TclUnixSetBlockingMode(statePtr->fds.fd,
+		    statePtr->cachedBlocking) < 0) {
+	error = errno;
+    }
+#endif
     statePtr->connectError = error;
     CLEAR_BITS(statePtr->flags, TCP_ASYNC_CONNECT);
     if (async_callback) {
