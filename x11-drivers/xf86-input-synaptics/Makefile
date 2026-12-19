PORTNAME=	xf86-input-synaptics
PORTVERSION=	1.10.1
PORTREVISION=	1
CATEGORIES=	x11-drivers
DISTFILES=	${PORTNAME}-${PORTVERSION}.tar.xz

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X.Org synaptics input driver

LICENSE=	mit HPND-sell-variant
LICENSE_COMB=	multi
LICENSE_NAME_HPND-sell-variant=	Historical Permission Notice and Disclaimer, sell variant
LICENSE_FILE_mit=	${WRKSRC}/COPYING
LICENSE_FILE_HPND-sell-variant=	${WRKSRC}/COPYING
LICENSE_PERMS_HPND-sell-variant=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		pathfix xorg xorg-cat:driver tar:xz
USE_XORG=	x11 xtst

OPTIONS_DEFINE=	EVDEV
OPTIONS_DEFAULT=	EVDEV
EVDEV_DESC=	Use evdev for input events (requires kernel support)

EVDEV_CONFIGURE_ENV=	BUILD_EVENTCOMM=yes
EVDEV_BUILD_DEPENDS=	${LOCALBASE}/include/linux/input.h:devel/evdev-proto
EVDEV_LIB_DEPENDS=	libevdev.so:devel/libevdev

CONFIGURE_TARGET=	${ARCH}-portbld-freebsd11.4

.include <bsd.port.mk>
