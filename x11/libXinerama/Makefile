PORTNAME=	libXinerama
PORTVERSION=	1.1.6
CATEGORIES=	x11

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X11 Xinerama library

LICENSE=	mit MIT_OPEN_GROUP X11_NO_PERMIT
LICENSE_COMB=	multi
LICENSE_NAME_MIT_OPEN_GROUP=	MIT Open Group variant
LICENSE_NAME_X11_NO_PERMIT=	X11 no permit persons clause
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS_MIT_OPEN_GROUP=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_X11_NO_PERMIT=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		tar:xz cpe xorg xorg-cat:lib
USE_XORG=	x11 xext xorgproto
CPE_PRODUCT=	libxinerama
CPE_VENDOR=	x

.include <bsd.port.mk>
