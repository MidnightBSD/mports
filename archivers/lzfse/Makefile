PORTNAME=	lzfse
DISTVERSIONPREFIX=	${PORTNAME}-
DISTVERSION=	1.0
PORTREVISION=	1
PORTEPOCH=	1
CATEGORIES=	archivers

PATCH_SITES=	https://github.com/lzfse/lzfse/commit/
PATCHFILES=	570967857b31ff77eb355cdf8eb583fbb4d70177.patch:-p1

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Lempel-Ziv style data compression algorithm
WWW=		https://github.com/lzfse/lzfse

LICENSE=	bsd3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake
USE_LDCONFIG=	yes

USE_GITHUB=	yes

TEST_TARGET=	test

CMAKE_OFF=	CMAKE_C_EXTENSIONS

.include <bsd.port.mk>
