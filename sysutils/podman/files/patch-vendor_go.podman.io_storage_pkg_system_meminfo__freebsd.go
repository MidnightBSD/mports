--- vendor/go.podman.io/storage/pkg/system/meminfo_freebsd.go.orig
+++ vendor/go.podman.io/storage/pkg/system/meminfo_freebsd.go
@@ -10,6 +10,7 @@
 	"golang.org/x/sys/unix"
 )
 
+// #include <stdlib.h>
 // #include <unistd.h>
 // #include <sys/vmmeter.h>
 // #include <sys/sysctl.h>
@@ -17,15 +18,22 @@
 import "C"
 
 func getMemInfo() (int64, int64, error) {
-	data, err := unix.SysctlRaw("vm.vmtotal")
-	if err != nil {
+	// Read into a full-size buffer instead of asking the kernel for the
+	// size first: MidnightBSD kernels report the FreeBSD 11 vmtotal size
+	// to a NULL-buffer query from native binaries (p_osrel is compared
+	// against FreeBSD P_OSREL_VMTOTAL64).
+	var vmt C.struct_vmtotal
+	size := C.size_t(C.sizeof_struct_vmtotal)
+	name := C.CString("vm.vmtotal")
+	defer C.free(unsafe.Pointer(name))
+	if rc, err := C.sysctlbyname(name, unsafe.Pointer(&vmt), &size, nil, 0); rc != 0 {
 		return -1, -1, fmt.Errorf("can't get kernel info: %w", err)
 	}
-	if len(data) != C.sizeof_struct_vmtotal {
-		return -1, -1, fmt.Errorf("unexpected vmtotal size %d", len(data))
+	if size != C.sizeof_struct_vmtotal {
+		return -1, -1, fmt.Errorf("unexpected vmtotal size %d", size)
 	}
 
-	total := (*C.struct_vmtotal)(unsafe.Pointer(&data[0]))
+	total := &vmt
 
 	pagesize := int64(C.sysconf(C._SC_PAGESIZE))
 	npages := int64(C.sysconf(C._SC_PHYS_PAGES))
