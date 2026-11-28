PORTNAME=	opencc
PORTVERSION=	11.5
CATEGORIES=	chinese converters
PKGNAMEPREFIX=	bsdconv-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	OpenCC conversion module for bsdconv
WWW=		https://github.com/buganini/bsdconv-opencc

LICENSE=	bsd2

BUILD_DEPENDS=	${LOCALBASE}/bin/bsdconv-mktable:converters/bsdconv
LIB_DEPENDS=	libbsdconv.so:converters/bsdconv \
		libopencc.so:chinese/opencc

PLIST_FILES=	share/bsdconv/inter/OPENCC \
		share/bsdconv/inter/OPENCC.man \
		share/bsdconv/inter/OPENCC.so

FAKE_OPTS=	trueprefix

USE_GITHUB=	yes
GH_ACCOUNT=	buganini
GH_PROJECT=	${PKGNAMEPREFIX}${PORTNAME}

pre-install:
	${MKDIR} ${PREFIX}/share/bsdconv/inter/

post-install:
	${STRIP_CMD} ${PREFIX}/share/bsdconv/inter/OPENCC.so

.include <bsd.port.mk>
