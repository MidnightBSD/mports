PORTNAME=	psftools
DISTVERSION=	1.0.14
PORTREVISION=	1
CATEGORIES=	x11-fonts
MASTER_SITES=	http://www.seasip.info/Unix/PSF/

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Converters for simple fixed-width bitmap fonts
WWW=		https://www.seasip.info/Unix/PSF/

LICENSE=	gpl2
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		libtool
USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
CONFIGURE_ARGS=	--disable-static
INSTALL_TARGET=	install-strip

PORTSCOUT=	ignore:1

.include <bsd.port.mk>
