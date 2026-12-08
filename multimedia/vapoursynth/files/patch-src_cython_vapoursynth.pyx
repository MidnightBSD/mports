--- src/cython/vapoursynth.pyx.orig	2021-02-26 21:36:22 UTC
+++ src/cython/vapoursynth.pyx
@@ -457 +457 @@
-cdef void __stdcall message_handler_wrapper(int msgType, const char *msg, void *userData) nogil:
+cdef void __stdcall message_handler_wrapper(int msgType, const char *msg, void *userData) noexcept nogil:
@@ -659 +659 @@
-cdef void __stdcall frameDoneCallbackRaw(void *data, const VSFrameRef *f, int n, VSNodeRef *node, const char *errormsg) nogil:
+cdef void __stdcall frameDoneCallbackRaw(void *data, const VSFrameRef *f, int n, VSNodeRef *node, const char *errormsg) noexcept nogil:
@@ -680 +680 @@
-cdef void __stdcall frameDoneCallbackOutput(void *data, const VSFrameRef *f, int n, VSNodeRef *node, const char *errormsg) with gil:
+cdef void __stdcall frameDoneCallbackOutput(void *data, const VSFrameRef *f, int n, VSNodeRef *node, const char *errormsg) noexcept with gil:
@@ -2083 +2083 @@
-cdef void __stdcall freeFunc(void *pobj) nogil:
+cdef void __stdcall freeFunc(void *pobj) noexcept nogil:
@@ -2090 +2090 @@
-cdef void __stdcall publicFunction(const VSMap *inm, VSMap *outm, void *userData, VSCore *core, const VSAPI *vsapi) nogil:
+cdef void __stdcall publicFunction(const VSMap *inm, VSMap *outm, void *userData, VSCore *core, const VSAPI *vsapi) noexcept nogil:
