--- src/aiff.c.orig
+++ src/aiff.c
@@ -1213,7 +1213,13 @@
 
 	/* PEAK chunk. */
 	if ((k = psf_find_read_chunk_m32 (&psf->rchunks, PEAK_MARKER)) >= 0)
-	{	psf->header.indx = psf->rchunks.chunks [k].offset - 8 ;
+	{	/* A later COMM chunk may have discarded peak_info (CVE-2026-159356),
+		** or changed the channel count. Based on upstream PR #1246.
+		*/
+		if (psf->peak_info == NULL || psf->rchunks.chunks [k].len != AIFF_PEAK_CHUNK_SIZE (psf->sf.channels))
+			return SFE_INTERNAL ;
+
+		psf->header.indx = psf->rchunks.chunks [k].offset - 8 ;
 		psf_binheader_writef (psf, "Em4", BHWm (PEAK_MARKER), BHW4 (AIFF_PEAK_CHUNK_SIZE (psf->sf.channels))) ;
 		psf_binheader_writef (psf, "E44", BHW4 (1), BHW4 (time (NULL))) ;
 		for (ch = 0 ; ch < psf->sf.channels ; ch++)
