--- src/load-graph.cpp.orig	2015-01-23 09:15:58.000000000 +0100
+++ src/load-graph.cpp	2015-04-06 20:28:18.053368000 +0200
@@ -473,1 +473,1 @@
-        guint64 pow2 = std::floor(log2(new_max));
+	guint64 pow2 = std::floor(log(new_max) / log(2));
