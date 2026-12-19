PORTNAME=	xf86-input-vmmouse
PORTVERSION=	13.2.1
PORTREVISION=	1
CATEGORIES=	x11-drivers

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X.Org vmmouse input driver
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

USES=		gmake tar:xz xorg-cat:driver
CONFIGURE_TARGET=	${ARCH}-portbld-freebsd12.4

ONLY_FOR_ARCHS=	i386 amd64
ONLY_FOR_ARCHS_REASON=	vmmouse protocol is only supported on x86-compatible architectures

.include <bsd.port.mk>
