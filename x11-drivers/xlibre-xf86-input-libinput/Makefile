PORTNAME=	xlibre-xf86-input-libinput
PORTVERSION=	25.0.1
CATEGORIES=	x11-drivers

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	XLibre libinput input driver
WWW=		https://github.com/X11Libre/xf86-input-libinput/

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		pathfix xlibre-cat:driver

GH_TAGNAME=	c79ac4b

BUILD_DEPENDS=	${LOCALBASE}/include/linux/input.h:devel/evdev-proto
LIB_DEPENDS=	libinput.so:x11/libinput

.include <bsd.port.mk>
