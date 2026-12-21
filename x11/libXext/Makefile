PORTNAME=	libXext
PORTVERSION=	1.3.7
PORTEPOCH=	1
CATEGORIES=	x11

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X11 Extension library
WWW=		https://www.freedesktop.org/Software/xlibs

LICENSE=	mit iscl X11-variant HPND HPND-sell-variant
LICENSE_COMB=	multi
LICENSE_NAME_X11-variant=	X11 license
LICENSE_NAME_HPND=	Historical Permission Notice and Disclaimer
LICENSE_NAME_HPND-sell-variant=	Historical Permission Notice and Disclaimer, sell variant
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS_X11-variant=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_HPND=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_HPND-sell-variant=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		cpe tar:xz xorg xorg-cat:lib
USE_XORG=	x11 xau xorgproto
CPE_VENDOR=	x
CPE_PRODUCT=	libxext

CONFIGURE_ARGS+=--disable-specs --without-xmlto
INSTALL_TARGET=	install-strip

.include <bsd.port.mk>
