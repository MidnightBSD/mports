PKGNAMESUFFIX=	-viewer
PORTREVISION=	4
CATEGORIES=	net

COMMENT=	TigerVNC Viewer
WWW=		https://tigervnc.org/

USES+=		gnome iconv jpeg magick:7,build xorg
USE_XORG+=	ice pixman sm x11 xcursor xext xfixes xft xi xinerama xrender xrandr

LIB_DEPENDS+=	libfontconfig.so:x11-fonts/fontconfig \
		libpng.so:graphics/png \
		libfltk.so:x11-toolkits/fltk \
		libnettle.so:security/nettle \
		libgmp.so:math/gmp

OPTIONS_DEFINE=	DOCS GNUTLS H264 NLS
OPTIONS_DEFAULT=	GNUTLS H264
OPTIONS_SUB=	yes
H264_DESC=	H.264 decoding support
H264_CMAKE_BOOL=	ENABLE_H264
H264_LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg \
			libavutil.so:multimedia/ffmpeg \
			libswscale.so:multimedia/ffmpeg
NLS_CMAKE_BOOL=	ENABLE_NLS
NLS_USES=	gettext
GNUTLS_CMAKE_BOOL=	ENABLE_GNUTLS
GNUTLS_LIB_DEPENDS=	libtasn1.so:security/libtasn1 \
			libgcrypt.so:security/libgcrypt \
			libgpg-error.so:security/libgpg-error \
			libgnutls.so:security/gnutls

DESKTOP_ENTRIES=	"TigerVNC viewer" "Connect to VNC server and display remote desktop" \
				"${PORTNAME}" "vncviewer" "Network;" false
DESCR=		${.CURDIR}/pkg-descr

post-patch:
	# do not build server components and tests
	@${REINPLACE_CMD} \
		-e 's|add_subdirectory(unix)||' \
		-e 's|add_subdirectory(tests)||' \
		${WRKSRC}/CMakeLists.txt

MASTERDIR=	${.CURDIR}/../tigervnc-server
.include "${MASTERDIR}/Makefile.common.mk"

# TigerVNC 1.16 adds application metadata, icons and translations.
.if ${PORTVERSION} == "1.13.1"
PLIST_SUB+=	TIGERVNC116="@comment "
.else
PLIST_SUB+=	TIGERVNC116=""
.endif
