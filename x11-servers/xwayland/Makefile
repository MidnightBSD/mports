PORTNAME=	xwayland
PORTVERSION=	26.1.0
PORTEPOCH=	1
CATEGORIES=	x11-servers
MASTER_SITES=	XORG/individual/xserver

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X11 server as Wayland client
WWW=		https://wayland.freedesktop.org/

LICENSE=	mit bsd3 sgi XORG_ADOBE XORG_HPND_SELL \
		XORG_HPND_SELL_MIT XORG_ICU XORG_KHRONOS \
		XORG_MIT_OPEN_GROUP XORG_NTP XORG_SGI_B_2 \
		XORG_SMLNJ XORG_X11 XORG_X11_NO_PERMIT
LICENSE_COMB=	multi
LICENSE_NAME_XORG_ADOBE=	Adobe Display PostScript License
LICENSE_NAME_XORG_HPND_SELL=	Historical Permission Notice and Disclaimer - sell variant
LICENSE_NAME_XORG_HPND_SELL_MIT=	Historical Permission Notice and Disclaimer - X server variant
LICENSE_NAME_XORG_ICU=	ICU License
LICENSE_NAME_XORG_KHRONOS=	MIT with Khronos credit
LICENSE_NAME_XORG_MIT_OPEN_GROUP=	MIT Open Group variant
LICENSE_NAME_XORG_NTP=	NTP License
LICENSE_NAME_XORG_SGI_B_2=	SGI Free Software License B 2.0
LICENSE_NAME_XORG_SMLNJ=	Standard ML of New Jersey License
LICENSE_NAME_XORG_X11=	X11 License
LICENSE_NAME_XORG_X11_NO_PERMIT=	X11 License - no permit persons variant
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_FILE_sgi=	${FILESDIR}/LICENSE-XKB-SGI
LICENSE_FILE_XORG_KHRONOS=	${FILESDIR}/LICENSE-KHRONOS

.for _lic in ${LICENSE:Nmit:Nbsd3:Nsgi}
LICENSE_PERMS_${_lic}=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
.endfor

BUILD_DEPENDS=	evdev-proto>0:devel/evdev-proto \
		${LOCALBASE}/include/GL/internal/dri_interface.h:graphics/mesa-dri \
		wayland-protocols>=1.30:graphics/wayland-protocols
LIB_DEPENDS=	libdrm.so:graphics/libdrm \
		libepoxy.so:graphics/libepoxy \
		libwayland-client.so:graphics/wayland \
		libxcvt.so:x11/libxcvt
RUN_DEPENDS=	xkbcomp:x11/xkbcomp \
		xkeyboard-config>0:x11/xkeyboard-config \
		gcc14:lang/gcc14

CONFLICTS_INSTALL=	${PORTNAME}-devel

USES=		compiler:c11 cpe gl meson pathfix pkgconfig xorg tar:xz
CPE_VENDOR=	x.org
CPE_PRODUCT=	xwayland
USE_GL=		egl gbm gl
USE_XORG=	pixman xau xdmcp xfont2 xkbfile xshmfence xtrans

NO_TEST=	yes

MESON_ARGS=	-Dxvfb=false \
		-Dxcsecurity=true \
		-Dxkb_output_dir=/var/lib/xkb \
		-Ddefault_font_path="${DEFAULT_FONTPATH_LIST:ts,}"

# Keep in sync with xorg-server
FONTPATH_ROOT?=	${LOCALBASE}/share/fonts
FONTPATHD?=	${PREFIX}/etc/X11/fontpath.d
DEFAULT_FONTPATH_LIST=	\
	${FONTPATH_ROOT}/misc/	\
	${FONTPATH_ROOT}/TTF/ \
	${FONTPATH_ROOT}/OTF/ \
	${FONTPATH_ROOT}/Type1/ \
	${FONTPATH_ROOT}/100dpi/ \
	${FONTPATH_ROOT}/75dpi/ \
	catalogue:${FONTPATHD}

OPTIONS_DEFINE=		CSD EI
OPTIONS_DEFAULT=	CSD EI

CSD_DESC=		Client-side decorations via libdecor
CSD_LIB_DEPENDS=	libdecor-0.so:x11-toolkits/libdecor
CSD_MESON_TRUE=		libdecor

EI_DESC=		Emulated input via libei
EI_LIB_DEPENDS=		libei.so:x11/libei
EI_MESON_OFF=		-Dxwayland_ei=false

.include <bsd.port.mk>
