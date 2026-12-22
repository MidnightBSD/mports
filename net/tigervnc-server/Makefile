PKGNAMESUFFIX=	-server
PORTREVISION=	1

COMMENT=	TigerVNC Server
WWW=		https://tigervnc.org/

PATCH_DEPENDS+=	${NONEXISTENT}:x11-servers/xorg-server:patch
BUILD_DEPENDS+=	${LOCALBASE}/include/GL/internal/dri_interface.h:graphics/mesa-dri \
		${LOCALBASE}/libdata/pkgconfig/fontutil.pc:x11-fonts/font-util \
		bash:shells/bash \
		meson:devel/meson \
		ninja:devel/ninja
LIB_DEPENDS=	libxshmfence.so:x11/libxshmfence \
		libxcvt.so:x11/libxcvt \
		libnettle.so:security/nettle \
		libgmp.so:math/gmp
# almost equivalent to x11-servers/xorg-server's
RUN_DEPENDS+=	${LOCALBASE}/share/X11/xkb/rules/base:x11/xkeyboard-config \
		xkbcomp:x11/xkbcomp \
		xauth:x11/xauth

USES+=		compiler:c11 gl jpeg perl5 pkgconfig ssl shebangfix xorg
USE_PERL5=	run
USE_LDCONFIG=	yes
USE_GL+=	gl
USE_XORG+=	ice pixman sm x11 xau xdamage xdmcp xext xfixes xfont2 \
		xkbfile xorg-macros xorgproto xrandr xrender xtrans xtst

SHEBANG_FILES=	unix/vncserver/vncsession-start.in
BINARY_WRAPPERS=	gm4

OPTIONS_DEFINE=	DOCS GNUTLS H264 PAM PWQUALITY
OPTIONS_DEFAULT=	GNUTLS H264 PAM
OPTIONS_SUB=	yes
GNUTLS_CMAKE_BOOL=	ENABLE_GNUTLS
GNUTLS_LIB_DEPENDS=	libtasn1.so:security/libtasn1 \
			libgcrypt.so:security/libgcrypt \
			libgpg-error.so:security/libgpg-error \
			libgnutls.so:security/gnutls
H264_DESC=	Build H.264 decoder in shared RFB library
H264_CMAKE_BOOL=	ENABLE_H264
H264_LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg \
			libavutil.so:multimedia/ffmpeg \
			libswscale.so:multimedia/ffmpeg
PAM_CMAKE_BOOL=	ENABLE_PAM
PWQUALITY_DESC=	Password quality checking
PWQUALITY_CMAKE_BOOL=	ENABLE_PWQUALITY
PWQUALITY_LIB_DEPENDS=	libpwquality.so:security/libpwquality

FONTPATH_ROOT?=	${LOCALBASE}/share/fonts
FONTPATHD?=	${PREFIX}/etc/X11/fontpath.d
DEFAULT_FONTPATH_LIST= \
	${FONTPATH_ROOT}/misc/  \
	${FONTPATH_ROOT}/TTF/ \
	${FONTPATH_ROOT}/OTF/ \
	${FONTPATH_ROOT}/Type1/ \
	${FONTPATH_ROOT}/100dpi/ \
	${FONTPATH_ROOT}/75dpi/ \
	catalogue:${FONTPATHD}
CFLAGS+=	-I${LOCALBASE}/include/libdrm

# This is server port, disabling some features
# - disable vncviewer
# - server is not internationalized
CMAKE_ARGS+=	-DBUILD_VIEWER:BOOL=false -DENABLE_NLS:BOOL=false

TIGERVNC_XORG_PATCH_VER=	${MAKE} -C "${.CURDIR}/../../x11-servers/xorg-server" -V 'PORTVERSION:C,[.].*,,'
XORG_WRKSRC=	${MAKE} -C ${.CURDIR}/../../x11-servers/xorg-server -VWRKSRC

pre-patch:
	${CP} -R $$(${XORG_WRKSRC})/ ${WRKSRC}/unix/xserver/

post-patch:
	# do not build tests
	${REINPLACE_CMD} -e 's|add_subdirectory(tests)||' ${WRKSRC}/CMakeLists.txt
	cd ${WRKSRC}/unix/xserver/ && ${PATCH} -p1 < ${WRKSRC}/unix/xserver$$(${TIGERVNC_XORG_PATCH_VER}).patch

post-build:
	cd ${WRKSRC}/unix/xserver && ${SETENV} ${CONFIGURE_ENV} ${MAKE_ENV} \
	    ${LOCALBASE}/bin/meson setup _vncbuild --prefix=${PREFIX} \
	    -Dxorg=false -Dxnest=false -Dxvfb=false -Dxephyr=false \
	    -Dglamor=false -Ddri1=false -Ddri2=false -Ddri3=false \
	    -Ddocs=false -Ddevel-docs=false \
	    -Ddefault_font_path="${DEFAULT_FONTPATH_LIST:ts,}" \
	    -Dfontrootdir=${LOCALBASE}/share/fonts \
	    -Dserverconfigdir=${LOCALBASE}/lib/X11 \
	    -Dxkb_dir=${LOCALBASE}/share/X11/xkb \
	    -Dxkb_bin_dir=${LOCALBASE}/bin \
	    -Dtigervnc_srcdir=${WRKSRC} -Dtigervnc_builddir=${WRKSRC}
	cd ${WRKSRC}/unix/xserver && ${SETENV} ${MAKE_ENV} \
	    ${LOCALBASE}/bin/ninja -C _vncbuild -j${MAKE_JOBS_NUMBER}

post-fake:
	# Install v1.10.0 vncserver script and manpage.
	# See: https://cgit.freebsd.org/ports/commit/net/tigervnc-server?id=e6d3d07
	${INSTALL_SCRIPT} ${FILESDIR}/v1.10.0-vncserver ${FAKE_DESTDIR}${PREFIX}/bin/vncserver
	${INSTALL_MAN} ${FILESDIR}/v1.10.0-vncserver.man ${FAKE_DESTDIR}${PREFIX}/share/man/man8/vncserver.8

post-install:
	${INSTALL_PROGRAM} ${WRKSRC}/unix/xserver/_vncbuild/hw/vnc/Xvnc ${PREFIX}/bin/Xvnc
	${MKDIR} ${PREFIX}/lib/xorg/modules/extensions
	${INSTALL_LIB} ${WRKSRC}/unix/xserver/_vncbuild/hw/vnc/libvnc.so ${PREFIX}/lib/xorg/modules/extensions/libvnc.so
	${INSTALL_MAN} ${WRKSRC}/unix/xserver/_vncbuild/hw/vnc/Xvnc.1 ${PREFIX}/share/man/man1/Xvnc.1

.include "${.CURDIR}/Makefile.common.mk"

# keep in sync with all platforms where libunwind is available
.if (${ARCH} == amd64 || ${ARCH} == i386)
LIB_DEPENDS+=	libunwind.so:devel/libunwind
.endif
