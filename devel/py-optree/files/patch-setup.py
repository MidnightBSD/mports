--- setup.py.orig	2027-01-02 14:14:44.678815000 -0500
+++ setup.py	2027-01-02 14:14:44.806136000 -0500
@@ -311,10 +311,13 @@
                 cmake_args += [f'-Dpybind11_DIR={pybind11.get_cmake_dir()}']
 
         build_args = ['--config', config]
-        if 'CMAKE_BUILD_PARALLEL_LEVEL' not in os.environ and bool(getattr(self, 'parallel', 0)):
-            build_args += ['--parallel', str(self.parallel)]
-        else:
-            build_args += ['--parallel']
+        # A bare --parallel runs "make -j", which BSD make rejects.  CMake reads
+        # CMAKE_BUILD_PARALLEL_LEVEL only when --parallel is not given.
+        if 'CMAKE_BUILD_PARALLEL_LEVEL' not in os.environ:
+            if bool(getattr(self, 'parallel', 0)):
+                build_args += ['--parallel', str(self.parallel)]
+            else:
+                build_args += ['--parallel']
         build_args += ['--target', ext.target, '--']
 
         self.mkpath(str(build_temp))
