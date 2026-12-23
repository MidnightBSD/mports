--- test/run-test.sh.orig
+++ test/run-test.sh
@@ -62,5 +62,7 @@
-if type rbenv > /dev/null 2>&1; then
+if [ -n "${RUBY}" ]; then
+  :
+elif type rbenv > /dev/null 2>&1; then
   RUBY="$(rbenv which ruby)"
 else
   RUBY=ruby
 fi
