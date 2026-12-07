--- drivers/gpu/drm/i915/i915_gpu_error.c.orig
+++ drivers/gpu/drm/i915/i915_gpu_error.c
@@ -152,7 +152,6 @@
 	e->bytes += len;
 }
 
-#ifdef __linux__
 static void i915_error_puts(struct drm_i915_error_state_buf *e, const char *str)
 {
 	unsigned len;
@@ -168,7 +167,6 @@
 	memcpy(e->buf + e->bytes, str, len);
 	e->bytes += len;
 }
-#endif
 
 #define err_printf(e, ...) i915_error_printf(e, __VA_ARGS__)
 #define err_puts(e, s) i915_error_puts(e, s)
@@ -438,12 +436,10 @@
 	pool_fini(&c->pool);
 }
 
-#ifdef __linux__
 static void err_compression_marker(struct drm_i915_error_state_buf *m)
 {
 	err_puts(m, "~");
 }
-#endif
 
 #endif
 
@@ -625,7 +621,6 @@
 			       const struct intel_engine_cs *engine,
 			       const struct i915_vma_coredump *vma)
 {
-#ifdef __linux__
 	char out[ASCII85_BUFSZ];
 	struct page *page;
 
@@ -662,7 +657,6 @@
 			err_puts(m, ascii85_encode(addr[i], out));
 	}
 	err_puts(m, "\n");
-#endif
 }
 
 static void err_print_capabilities(struct drm_i915_error_state_buf *m,
