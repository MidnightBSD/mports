PORTNAME=	Test-Most
PORTVERSION=	0.42
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:DCANTRELL
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Perl extension for most commonly needed test functions and features
WWW=		https://metacpan.org/release/Test-Most

LICENSE=	artistic gpl+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/README

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Exception-Class>=1.14:devel/p5-Exception-Class \
		p5-Test-Deep>=0.119:devel/p5-Test-Deep \
		p5-Test-Differences>=0.64:devel/p5-Test-Differences \
		p5-Test-Exception>=0.43:devel/p5-Test-Exception \
		p5-Test-Warn>=0.30:devel/p5-Test-Warn

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	YES

.include <bsd.port.mk>
