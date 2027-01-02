--- packages/amesos2/src/KLU2/Include/klu2_ordinaltraits.h.orig	2027-01-02 14:27:54.049287000 -0500
+++ packages/amesos2/src/KLU2/Include/klu2_ordinaltraits.h	2027-01-02 14:27:54.070997000 -0500
@@ -85,6 +85,8 @@
     }
 };
 
+// On ILP32 ptrdiff_t is int, which is already specialized above.
+#ifdef __LP64__
 template<>
 struct KLU_OrdinalTraits<ptrdiff_t>
 {
@@ -121,5 +123,6 @@
         return(trilinos_colamd_l_recommended(nnz, n_row, n_col));
     }
 };
+#endif
 
 #endif
