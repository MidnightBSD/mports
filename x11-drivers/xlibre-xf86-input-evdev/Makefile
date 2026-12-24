PORTNAME=	xlibre-xf86-input-evdev
PORTVERSION=	25.0.0
CATEGORIES=	x11-drivers

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	XLibre event device input driver
WWW=		https://github.com/X11Libre/xf86-input-evdev/

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${LOCALBASE}/include/linux/input.h:devel/evdev-proto
LIB_DEPENDS=	libevdev.so:devel/libevdev \
		libmtdev.so:devel/libmtdev \
		libudev.so:devel/libudev-devd
RUN_DEPENDS=	webcamd>=3.1.0.1:multimedia/webcamd

USES=		pathfix xlibre-cat:driver

.include <bsd.port.mk>
