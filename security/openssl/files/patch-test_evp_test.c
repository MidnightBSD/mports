--- test/evp_test.c.orig
+++ test/evp_test.c
@@ -5090,7 +5090,10 @@ static int run_test(EVP_TEST *t)
                 t->s.test_file, t->s.start, t->meth->name);
             return 0;
         }
-        if (!check_test_error(t)) {
+        /* A test may decide at run time that it must be skipped. */
+        if (t->skip) {
+            t->s.numskip++;
+        } else if (!check_test_error(t)) {
             TEST_openssl_errors();
             t->s.errors++;
         }
