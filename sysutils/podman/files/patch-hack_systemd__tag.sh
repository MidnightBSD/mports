--- hack/systemd_tag.sh.orig
+++ hack/systemd_tag.sh
@@ -1,4 +1,9 @@
 #!/usr/bin/env bash
+# MidnightBSD 4.1+ base ships a libsystemd compatibility shim. Do not build
+# podman with systemd support; behave as on FreeBSD and older MidnightBSD.
+if [ "$(uname -s)" = "MidnightBSD" ]; then
+	exit 0
+fi
 ${CPP:-${CC:-cc} -E} ${CPPFLAGS} - > /dev/null 2> /dev/null << EOF
 #include <systemd/sd-daemon.h>
 EOF
