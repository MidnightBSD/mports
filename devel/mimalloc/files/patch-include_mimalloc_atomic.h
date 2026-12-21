--- include/mimalloc/atomic.h.orig	2026-04-28 00:00:00 UTC
+++ include/mimalloc/atomic.h
@@ -496,6 +496,51 @@ static inline void mi_mutex_done(mi_mutex_t* lock) {
   (void)(lock);
 }
 
+#elif defined(__FreeBSD__) || defined(__MidnightBSD__)
+
+#include <sys/types.h>
+#include <sys/umtx.h>
+
+// On MidnightBSD and FreeBSD, PTHREAD_MUTEX_INITIALIZER is NULL and libthr's
+// first pthread_mutex_lock() lazily allocates via calloc(), which recurses
+// back into mimalloc when overriding malloc. Use _umtx_op directly so locks
+// never allocate memory.
+typedef struct mi_mutex_s {
+  _Atomic(uint32_t) mutex;
+} mi_mutex_t;
+
+#define MI_MUTEX_INITIALIZER  { MI_ATOMIC_VAR_INIT(0) }
+
+static inline bool mi_mutex_try_acquire(mi_mutex_t* lock) {
+  uint32_t expected = 0;
+  return mi_atomic_cas_strong_acquire(&lock->mutex, &expected, (uint32_t)1);
+}
+static inline void mi_mutex_acquire(mi_mutex_t* lock) {
+  uint32_t expected = 0;
+  if (mi_atomic_cas_strong_acquire(&lock->mutex, &expected, (uint32_t)1)) {
+    return;
+  }
+  if (expected != 2) {
+    expected = mi_atomic_exchange_acq_rel(&lock->mutex, (uint32_t)2);
+  }
+  while (expected != 0) {
+    _umtx_op((void*)&lock->mutex, UMTX_OP_WAIT_UINT_PRIVATE, (unsigned long)2, NULL, NULL);
+    expected = mi_atomic_exchange_acq_rel(&lock->mutex, (uint32_t)2);
+  }
+}
+static inline void mi_mutex_release(mi_mutex_t* lock) {
+  if (mi_atomic_exchange_release(&lock->mutex, (uint32_t)0) == 2) {
+    _umtx_op((void*)&lock->mutex, UMTX_OP_WAKE_PRIVATE, (unsigned long)1, NULL, NULL);
+  }
+}
+static inline void mi_mutex_init(mi_mutex_t* lock) {
+  if (lock == NULL) return;
+  mi_atomic_store_relaxed(&lock->mutex, (uint32_t)0);
+}
+static inline void mi_mutex_done(mi_mutex_t* lock) {
+  (void)(lock);
+}
+
 #elif MI_USE_PTHREADS
 
 #include <string.h> // memcpy
