PORTNAME=	bug5
PORTVERSION=	1.18
CATEGORIES=	chinese converters

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Big5/GBK <-> UTF-8 translating layer in terminal
WWW=		https://github.com/buganini/bug5

LICENSE=	bsd2 bsd3
LICENSE_COMB=	multi

LIB_DEPENDS=	libbsdconv.so:converters/bsdconv

USE_GITHUB=	yes
GH_ACCOUNT=	buganini

MAKE_ARGS=	PREFIX=${PREFIX}

PLIST_FILES=	bin/bug5

post-install:
	${STRIP_CMD} ${PREFIX}/bin/bug5

.include <bsd.port.mk>
