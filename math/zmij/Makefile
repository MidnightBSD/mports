PORTNAME=	zmij
DISTVERSIONPREFIX=	v
DISTVERSION=	1.2
CATEGORIES=	math

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Fast floating-point to string conversion library
WWW=		https://github.com/vitaut/zmij

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake compiler:c++14-lang
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	vitaut

CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	ZMIJ_EXAMPLE ZMIJ_TEST

NO_TEST=	yes

.include <bsd.port.mk>
