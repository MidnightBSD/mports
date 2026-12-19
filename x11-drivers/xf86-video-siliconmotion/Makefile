PORTNAME=	xf86-video-siliconmotion
PORTVERSION=	1.7.10
PORTREVISION=	1
CATEGORIES=	x11-drivers

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X.Org siliconmotion display driver
WWW=		https://www.x.org/

LICENSE=	mit

USES=		tar:xz xorg-cat:driver

BROKEN_aarch64=		error: implicit declaration of function outb is invalid in C99
BROKEN_armv6=		error: implicit declaration of function outb is invalid in C99
BROKEN_armv7=		error: implicit declaration of function outb is invalid in C99

.include <bsd.port.mk>
