--- hack/sqlite_tag.sh.orig
+++ hack/sqlite_tag.sh
@@ -1,4 +1,9 @@
 #!/usr/bin/env bash
+# MidnightBSD base installs sqlite3.h, but go-sqlite3 has no freebsd
+# LDFLAGS for the libsqlite3 tag. Use the bundled sqlite, as on FreeBSD.
+if [ "$(uname -s)" = "MidnightBSD" ]; then
+	exit 0
+fi
 ${CPP:-${CC:-cc} -E} ${CPPFLAGS} - &> /dev/null << EOF
 #include <sqlite3.h>
 EOF
