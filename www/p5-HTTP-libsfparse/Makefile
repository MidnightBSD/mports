PORTNAME=	HTTP-libsfparse
PORTVERSION=	0.0.10
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:RRWO
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-v${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Parse and serialize HTTP structured fields
WWW=		https://metacpan.org/dist/HTTP-libsfparse

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Hash-Ordered>=0.009:devel/p5-Hash-Ordered \
		p5-Math-Int64>=0.52:math/p5-Math-Int64
TEST_DEPENDS=	p5-JSON>=0:converters/p5-JSON

USES=		perl5
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${PREFIX}/${SITE_ARCH_REL}/auto/HTTP/libsfparse/libsfparse.so

.include <bsd.port.mk>
