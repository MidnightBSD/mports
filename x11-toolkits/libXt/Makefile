PORTNAME=	libXt
DISTVERSION=	1.3.1
PORTEPOCH=	1
CATEGORIES=	x11-toolkits

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X Toolkit library
WWW=		https://www.freedesktop.org/wiki/Software/xlibs/

LICENSE=	mit HPND HPND_SELL MIT_OPEN_GROUP X11_LICENSE
LICENSE_COMB=	multi
LICENSE_NAME_HPND=	Historical Permission Notice and Disclaimer
LICENSE_NAME_HPND_SELL=	Historical Permission Notice and Disclaimer - sell variant
LICENSE_NAME_MIT_OPEN_GROUP=	MIT Open Group variant
LICENSE_NAME_X11_LICENSE=	X11 License
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS_HPND=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_HPND_SELL=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_MIT_OPEN_GROUP=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_X11_LICENSE=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		cpe tar:xz xorg xorg-cat:lib
USE_XORG=	x11 sm ice xorgproto
CPE_VENDOR=	x
CPE_PRODUCT=	libxt

CONFIGURE_ARGS=	--disable-specs

INSTALL_TARGET=	install-strip

post-patch:
	@${REINPLACE_CMD} 's/test.*-traditional.*;/true;/' \
		${WRKSRC}/configure

.include <bsd.port.mk>
