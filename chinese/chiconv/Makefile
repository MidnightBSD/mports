PORTNAME=	chiconv
PORTVERSION=	11.3
CATEGORIES=	chinese converters

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Auto chinese encoding converter
WWW=		https://github.com/buganini/chiconv

LICENSE=	iscl

LIB_DEPENDS=	libbsdconv.so:converters/bsdconv

USE_GITHUB=	yes
GH_ACCOUNT=	buganini

MAKE_ARGS=	PREFIX=${PREFIX}

PLIST_FILES=	bin/chiconv

post-install:
	${STRIP_CMD} ${PREFIX}/bin/chiconv

.include <bsd.port.mk>
