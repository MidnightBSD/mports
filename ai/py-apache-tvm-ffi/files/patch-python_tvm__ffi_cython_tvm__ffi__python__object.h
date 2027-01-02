--- python/tvm_ffi/cython/tvm_ffi_python_object.h.orig	2027-01-02 14:29:16.604694000 -0500
+++ python/tvm_ffi/cython/tvm_ffi_python_object.h	2027-01-02 14:29:16.623621000 -0500
@@ -292,6 +292,10 @@
  */
 struct PyCustomAllocHeader {
   PyObject* tagged_pyobj;
+#if UINTPTR_MAX == UINT32_MAX
+  // Pad to 16 bytes, keeping base at the end of the header.
+  char padding[16 - sizeof(PyObject*) - sizeof(TVMFFIObjectAllocHeader)];
+#endif
   TVMFFIObjectAllocHeader base;
 };
 
