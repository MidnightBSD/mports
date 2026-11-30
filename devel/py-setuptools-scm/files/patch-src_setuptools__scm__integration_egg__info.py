--- src/setuptools_scm/_integration/egg_info.py.orig
+++ src/setuptools_scm/_integration/egg_info.py
@@ -104,7 +104,9 @@ class ScmEggInfoMixin(_egg_info):
         if tracked is not None:
             manifest_filename = os.path.join(self.egg_info, "SOURCES.txt")
             mm = _ScmManifestMaker(self.distribution)
-            mm.ignore_egg_info_dir = self.ignore_egg_info_in_manifest  # type: ignore[attr-defined]
+            # setuptools 63 does not provide this option.
+            if hasattr(self, "ignore_egg_info_in_manifest"):
+                mm.ignore_egg_info_dir = self.ignore_egg_info_in_manifest  # type: ignore[attr-defined]
             mm.manifest = manifest_filename
             mm._tracked_files = tracked
             mm.run()
