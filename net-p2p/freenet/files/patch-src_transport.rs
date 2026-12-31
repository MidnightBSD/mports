--- src/transport.rs.orig
+++ src/transport.rs
@@ -964,10 +964,21 @@
         // Best-effort: failures log a warn and bind proceeds with whatever
         // buffer the kernel had — we don't fail bind over a tuning hint.
         const DESIRED_UDP_BUF_BYTES: usize = 16 * 1024 * 1024; // 16 MiB
-        if let Err(e) = sock.set_recv_buffer_size(DESIRED_UDP_BUF_BYTES) {
+        // BSD kernels refuse (ENOBUFS), rather than clamp, a request larger
+        // than kern.ipc.maxsockbuf allows, so halve it until one is accepted.
+        let set_largest = |set: &dyn Fn(usize) -> io::Result<()>| {
+            let mut size = DESIRED_UDP_BUF_BYTES;
+            loop {
+                match set(size) {
+                    Err(_) if size > 64 * 1024 => size /= 2,
+                    result => break result,
+                }
+            }
+        };
+        if let Err(e) = set_largest(&|size| sock.set_recv_buffer_size(size)) {
             tracing::warn!(error = %e, "failed to request UDP recv buffer size");
         }
-        if let Err(e) = sock.set_send_buffer_size(DESIRED_UDP_BUF_BYTES) {
+        if let Err(e) = set_largest(&|size| sock.set_send_buffer_size(size)) {
             tracing::warn!(error = %e, "failed to request UDP send buffer size");
         }
         sock.bind(&addr.into()).map_err(|e| {
