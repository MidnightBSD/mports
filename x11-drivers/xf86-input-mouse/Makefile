PORTNAME=	xf86-input-mouse
PORTVERSION=	2.0.1
PORTREVISION=	1
CATEGORIES=	x11-drivers

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X.Org mouse input driver
WWW=		https://www.x.org/

LICENSE=	X11-variant mit HPND-sell-variant
LICENSE_COMB=	multi
LICENSE_NAME_X11-variant=	X11 license
LICENSE_NAME_HPND-sell-variant=	Historical Permission Notice and Disclaimer, sell variant
LICENSE_FILE_X11-variant=	${WRKSRC}/COPYING
LICENSE_FILE_mit=	${WRKSRC}/COPYING
LICENSE_FILE_HPND-sell-variant=	${WRKSRC}/COPYING
LICENSE_PERMS_X11-variant=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_HPND-sell-variant=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		pathfix tar:xz xorg-cat:driver

CONFIGURE_TARGET=	${ARCH}-portbld-freebsd13.4

.include <bsd.port.mk>
