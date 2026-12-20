--- tools/profiler/rust-api/build.rs.orig	2026-12-05 11:55:00 UTC
+++ tools/profiler/rust-api/build.rs
@@ -89,6 +89,9 @@ fn generate_bindings() {
         // successfully. Otherwise, it fails to build because MarkerSchema has
         // some std::strings as its fields.
         .opaque_type("std::string")
+        // libc++ 21 basic_string::__self_view is emitted by bindgen 0.69 with an
+        // unbound _CharT parameter (bug 1979820).
+        .blocklist_type(".*basic_string___self_view.*")
         .opaque_type("std::unique_ptr")
         .opaque_type("mozilla::Maybe")
         .opaque_type("mozilla::MallocAllocPolicy")
