--- src/intel/dev/i915/intel_device_info.c.orig
+++ src/intel/dev/i915/intel_device_info.c
@@ -495,7 +495,48 @@
 
    return ret == 0;
 }
+
+#if defined(__FreeBSD__)
+#include <errno.h>
+#include <stdint.h>
+#include <stdlib.h>
+#include <unistd.h>
+
+/* drm-kmod rejects a zero-sized request with EINVAL before it checks
+ * whether userptr is supported at all (it is not without MMU notifiers),
+ * so the probe below would always report support.  Probe with a real
+ * page instead, retrying unsynchronized like patch-userptr does.
+ */
+static bool
+has_userptr(int fd)
+{
+   long pagesz = sysconf(_SC_PAGESIZE);
+   void *ptr = NULL;
+
+   if (pagesz <= 0 || posix_memalign(&ptr, pagesz, pagesz) != 0)
+      return false;
+
+   struct drm_i915_gem_userptr userptr = {
+      .user_ptr = (uintptr_t)ptr,
+      .user_size = pagesz,
+      .flags = 0,
+   };
 
+   int ret = intel_ioctl(fd, DRM_IOCTL_I915_GEM_USERPTR, &userptr);
+   if (ret != 0 && errno == ENODEV) {
+      userptr.flags = I915_USERPTR_UNSYNCHRONIZED;
+      ret = intel_ioctl(fd, DRM_IOCTL_I915_GEM_USERPTR, &userptr);
+   }
+
+   if (ret == 0) {
+      struct drm_gem_close close = { .handle = userptr.handle };
+      intel_ioctl(fd, DRM_IOCTL_GEM_CLOSE, &close);
+   }
+
+   free(ptr);
+   return ret == 0;
+}
+#else
 static bool
 has_userptr(int fd)
 {
@@ -509,6 +550,7 @@
 
    return errno == EINVAL;
 }
+#endif
 
 static void
 fixup_chv_device_info(struct intel_device_info *devinfo)
