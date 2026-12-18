--- src/mouse.c.orig
+++ src/mouse.c
@@ -299 +299,3 @@
-    pMse->buttons = xf86SetIntOption(pInfo->options, "Buttons", 0);
+    i = xf86SetIntOption(pInfo->options, "Buttons", 0);
+    if (i != 0)
+        pMse->buttons = i;
@@ -304,0 +307,24 @@
+
+    s = xf86SetStrOption(pInfo->options, "ButtonMapping", NULL);
+    if (s) {
+        int b, n = 0;
+        char *s1 = s;
+        /* keep getting numbers which are buttons */
+        while (s1 && n < MSE_MAXBUTTONS && (b = strtol(s1, &s1, 10)) != 0) {
+            /* check sanity for a button */
+            if (b < 0 || b > MSE_MAXBUTTONS) {
+                xf86Msg(X_WARNING,
+                        "ButtonMapping: Invalid button number = %d\n", b);
+                break;
+           };
+           pMse->buttonMap[n++] = 1 << (b-1);
+           if (b > pMse->buttons) pMse->buttons = b;
+        }
+        free(s);
+    }
+    /* get maximum of mapped buttons */
+    for (i = pMse->buttons-1; i >= 0; i--) {
+        int f = ffs (pMse->buttonMap[i]);
+        if (f > pMse->buttons)
+            pMse->buttons = f;
+    }
@@ -316,0 +343,2 @@
+	if (pMse->buttons < 3)
+            pMse->buttons = 3;
@@ -323,0 +352,2 @@
+    if (pMse->chordMiddle && pMse->buttons < 3)
+	    pMse->buttons = 3;
@@ -334 +364 @@
-
+    pMse->sensitivity = xf86SetRealOption(pInfo->options, "Sensitivity", 1.0);
@@ -444 +474,2 @@
-    s = xf86SetStrOption(pInfo->options, "ZAxisMapping", "4 5");
+    s = xf86SetStrOption(pInfo->options, "ZAxisMapping",
+        pMse->hasZ ? ( pMse->hasW ? "4 5 6 7" : "4 5" ) : "off");
@@ -451 +482,3 @@
-        if (!xf86NameCmp(s, "x")) {
+        if (!xf86NameCmp(s, "off")) {
+            msg = xstrdup("off");
+	} else if (!xf86NameCmp(s, "x")) {
@@ -584,30 +616,0 @@
-    s = xf86SetStrOption(pInfo->options, "ButtonMapping", NULL);
-    if (s) {
-       int b, n = 0;
-       char *s1 = s;
-       /* keep getting numbers which are buttons */
-       while (s1 && n < MSE_MAXBUTTONS && (b = strtol(s1, &s1, 10)) != 0) {
-           /* check sanity for a button */
-           if (b < 0 || b > MSE_MAXBUTTONS) {
-               xf86Msg(X_WARNING,
-                       "ButtonMapping: Invalid button number = %d\n", b);
-               break;
-           }
-           pMse->buttonMap[n++] = 1 << (b-1);
-           if (b > pMse->buttons) pMse->buttons = b;
-       }
-       free(s);
-    }
-    /* get maximum of mapped buttons */
-    for (i = pMse->buttons-1; i >= 0; i--) {
-        int f = ffs (pMse->buttonMap[i]);
-        if (f > pMse->buttons)
-            pMse->buttons = f;
-    }
-    if (origButtons != pMse->buttons)
-        buttons_from = X_CONFIG;
-    xf86Msg(buttons_from, "%s: Buttons: %d\n", pInfo->name, pMse->buttons);
-
-    pMse->doubleClickSourceButtonMask = 0;
-    pMse->doubleClickTargetButtonMask = 0;
-    pMse->doubleClickTargetButton = 0;
@@ -684 +686,0 @@
-    mPriv->sensitivity = xf86SetRealOption(pInfo->options, "Sensitivity", 1.0);
@@ -929,0 +932,2 @@
+    pMse->hasZ = 1;
+    pMse->hasW = 0;
@@ -2115 +2119 @@
-        if(pMse->wheelButton == 0)
+        if (pMse->wheelButton == 0)
@@ -2204,0 +2209,3 @@
+            } else {
+                pMse->wheelXDistance = 0;
+                pMse->wheelYDistance = 0;
@@ -2222 +2229 @@
-    if (dx || dy)
+    if ((dx || dy) && !pMse->disableXY)
@@ -2335 +2341,0 @@
-    mousePrivPtr mousepriv;
@@ -2340 +2345,0 @@
-    mousepriv = (mousePrivPtr)pMse->mousePriv;
@@ -2433,5 +2438,5 @@
-    if (mousepriv) {
-        mousepriv->fracdx += mousepriv->sensitivity*dx;
-        mousepriv->fracdy += mousepriv->sensitivity*dy;
-        mousepriv->fracdx -= ( dx=(int)(mousepriv->fracdx) );
-        mousepriv->fracdy -= ( dy=(int)(mousepriv->fracdy) );
+    if (pMse->sensitivity != 0) {
+        pMse->fracdx += pMse->sensitivity*dx;
+        pMse->fracdy += pMse->sensitivity*dy;
+        pMse->fracdx -= ( dx=(int)(pMse->fracdx) );
+        pMse->fracdy -= ( dy=(int)(pMse->fracdy) );
