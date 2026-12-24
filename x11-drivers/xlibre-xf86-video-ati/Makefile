PORTNAME=	xlibre-xf86-video-ati
PORTVERSION=	25.0.1
CATEGORIES=	x11-drivers

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	XLibre ati display driver
WWW=		https://github.com/X11Libre/xf86-video-ati/

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/COPYING

# No Radeon kernel driver on non-x86.
ONLY_FOR_ARCHS=		aarch64 amd64 i386
ONLY_FOR_ARCHS_REASON=	KMS is required and currently only available on x86/arm64

LIB_DEPENDS=	libpciaccess.so:devel/libpciaccess \
		libdrm_radeon.so:graphics/libdrm

USES=		gl xlibre xlibre-cat:driver
USE_GL=		gbm
USE_XORG=	pciaccess

CONFIGURE_ARGS+=--disable-udev

.include <bsd.port.mk>
