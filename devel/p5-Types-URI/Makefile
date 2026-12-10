PORTNAME=	Types-URI
PORTVERSION=	0.007
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:TOBYINK
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Perl extension for type constraints and coercions for URIs
WWW=		https://metacpan.org/release/Types-URI

LICENSE=	artistic gpl+
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Type-Tiny>=1.000000:devel/p5-Type-Tiny \
		p5-Types-Path-Tiny>0:devel/p5-Types-Path-Tiny \
		p5-Types-UUID>=0:devel/p5-Types-UUID \
		p5-URI>0:net/p5-URI \
		p5-URI-FromHash>0:net/p5-URI-FromHash
TEST_DEPENDS=	p5-Test-Requires>=0:devel/p5-Test-Requires

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	yes

.include <bsd.port.mk>
