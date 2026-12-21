PORTNAME=	libXfixes
DISTVERSION=	6.0.2
CATEGORIES=	x11

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X Fixes extension library
WWW=		https://www.freedesktop.org/Software/xlibs

LICENSE=	mit HPND-sell-variant
LICENSE_COMB=	multi
LICENSE_NAME_HPND-sell-variant=	Historical Permission Notice and Disclaimer, sell variant
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS_HPND-sell-variant=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		cpe tar:xz xorg xorg-cat:lib
USE_XORG=	x11 xorgproto
CPE_PRODUCT=	libxfixes
CPE_VENDOR=	x

INSTALL_TARGET=	install-strip

.include <bsd.port.mk>
