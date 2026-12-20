-- Fixes compatibility with newer setuptools versions that require
-- extension sources to be strings instead of Path objects.

--- tools/setup_helpers/extension.py.orig
+++ tools/setup_helpers/extension.py
@@ -116,8 +116,8 @@
         extension(
             name="torchaudio.lib._torchaudio",
             sources=[
-                _CSRC_DIR / "_torchaudio.cpp",
-                _CSRC_DIR / "utils.cpp",
+                str(_CSRC_DIR / "_torchaudio.cpp"),
+                str(_CSRC_DIR / "utils.cpp"),
             ],
             # Stops torch from linking libtorch_python, which is built per Python version.
             py_limited_api=True,
@@ -127,7 +127,7 @@
         ),
         extension(
             name="torchaudio.lib.libtorchaudio",
-            sources=[_CSRC_DIR / s for s in sources],
+            sources=[str(_CSRC_DIR / s) for s in sources],
             # Stops torch from linking libtorch_python, which is built per Python version.
             py_limited_api=True,
             extra_compile_args=extra_compile_args,
@@ -139,7 +139,7 @@
                 extension(
                     name="torchaudio.lib.torchaudio_prefixctc",
                     sources=[
-                        _CSRC_DIR / "cuctc" / "src" / s
+                        str(_CSRC_DIR / "cuctc" / "src" / s)
                         for s in ["ctc_prefix_decoder.cpp", "ctc_prefix_decoder_kernel_v2.cu", "python_binding.cpp"]
                     ],
                     # Stops torch from linking libtorch_python, which is built per Python version.
