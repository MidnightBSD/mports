PORTNAME=	libXmu
PORTVERSION=	1.3.1
PORTEPOCH=	1
CATEGORIES=	x11-toolkits

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X Miscellaneous Utilities libraries
WWW=		https://www.freedesktop.org/wiki/Software/xlibs/

LICENSE=	mit iscl HPND MIT_OPEN_GROUP X11_NO_PERMIT
LICENSE_COMB=	multi
LICENSE_NAME_HPND=	Historical Permission Notice and Disclaimer
LICENSE_NAME_MIT_OPEN_GROUP=	MIT Open Group variant
LICENSE_NAME_X11_NO_PERMIT=	X11 no permit persons clause
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS_HPND=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_MIT_OPEN_GROUP=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_X11_NO_PERMIT=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		tar:xz xorg xorg-cat:lib
USE_XORG=	xorgproto x11 xt xext

INSTALL_TARGET=	install-strip

.include <bsd.port.mk>
