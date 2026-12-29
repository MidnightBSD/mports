--- testsuite/tests/transfer/backup-crossdev-copy.py.orig	2026-12-28 00:00:00 UTC
+++ testsuite/tests/transfer/backup-crossdev-copy.py
@@ -15,17 +15,18 @@
 metadata(features={'cross_device'}, transports={'pipe'})
 
 scratch_dev = os.stat(SCRATCHDIR).st_dev
-TMPFS = None
+bak = None
 for cand in filter(None, (os.environ.get('RSYNC_TEST_TMP'), '/dev/shm', '/run/shm', os.environ.get('TMPDIR', '/tmp'))):
     try:
         if os.stat(cand).st_dev != scratch_dev and os.access(cand, os.W_OK):
-            TMPFS = cand
+            bak = tempfile.mkdtemp(prefix='rsync-bak-xdev-', dir=cand)
             break
     except OSError:
         continue
-if TMPFS is None:
+if bak is None:
     test_skipped("no writable cross-device dir (tmpfs) for --backup-dir EXDEV path",
                  capability='cross_device')
+TMPFS = os.path.dirname(bak)
 
 src = FROMDIR
 dst = SCRATCHDIR / 'bak-xdev-dst'
@@ -33,8 +34,6 @@
     rmtree(d)
 makepath(src, dst)
 
-bak = tempfile.mkdtemp(prefix='rsync-bak-xdev-', dir=TMPFS)
-
 (dst / 'reg').write_text('gen1\n')
 (src / 'reg').write_text('gen1\n' * 2)
 os.symlink('target-gen1', dst / 'lnk')
