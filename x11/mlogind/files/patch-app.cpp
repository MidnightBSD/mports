--- app.cpp.orig
+++ app.cpp
@@ -576,6 +576,13 @@
 		if (!testing) StopServer();
 		exit(ERR_EXIT);
 	}
+
+	/* Register Xrender before Xft does.  Xlib runs close hooks newest first,
+	 * and Xft still uses Xrender in its own hook.  In the wrong order that
+	 * leaves a stale Xrender entry which breaks the connection opened after
+	 * the X server is restarted. */
+	int render_event, render_error;
+	XRenderQueryExtension(Dpy, &render_event, &render_error);
 
 	/* Get screen and root window */
 	Scr = DefaultScreen(Dpy);
@@ -688,6 +695,7 @@
 				signal(SIGUSR1, User1Signal);
 				CreateServerAuth();
 				StartServer();
+				XRenderQueryExtension(Dpy, &render_event, &render_error);
 				Scr = DefaultScreen(Dpy);
 				Root = RootWindow(Dpy, Scr);
 				BackgroundPixmapId = XInternAtom(Dpy, "_XROOTPMAP_ID", False);
