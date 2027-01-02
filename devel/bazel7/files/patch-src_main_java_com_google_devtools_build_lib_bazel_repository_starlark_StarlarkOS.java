--- src/main/java/com/google/devtools/build/lib/bazel/repository/starlark/StarlarkOS.java.orig
+++ src/main/java/com/google/devtools/build/lib/bazel/repository/starlark/StarlarkOS.java
@@ -67,7 +67,9 @@
           <code>"os.name"</code> Java property converted to lower case).
           """)
   public String getName() {
-    return System.getProperty("os.name").toLowerCase(Locale.ROOT);
+    String name = System.getProperty("os.name").toLowerCase(Locale.ROOT);
+    // MidnightBSD is FreeBSD-derived and rulesets only know "freebsd".
+    return name.equals("midnightbsd") ? "freebsd" : name;
   }
 
   @StarlarkMethod(
