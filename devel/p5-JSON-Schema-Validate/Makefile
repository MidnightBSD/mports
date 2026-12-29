PORTNAME=	JSON-Schema-Validate
PORTVERSION=	0.9.3
DISTVERSIONPREFIX=	v
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:JDEGUEST
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Lean, recursion-safe JSON Schema validator for Draft 2020-12
WWW=		https://metacpan.org/dist/JSON-Schema-Validate

LICENSE=	artistic gpl+
LICENSE_COMB=	dual

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-JSON>=0:converters/p5-JSON
TEST_DEPENDS=	p5-Test-Pod>=1.52:devel/p5-Test-Pod

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
