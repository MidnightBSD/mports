PORTNAME=	Moose-Autobox
PORTVERSION=	0.16
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:ETHER
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Autoboxed wrappers for Native Perl datatypes
WWW=		https://metacpan.org/release/Moose-Autobox

LICENSE=	artistic gpl+
LICENSE_COMB=	dual

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-autobox>=2.23:devel/p5-autobox \
		p5-List-MoreUtils>=0.07:lang/p5-List-MoreUtils \
		p5-Moose>=0.42:devel/p5-Moose \
		p5-namespace-autoclean>=0:devel/p5-namespace-autoclean \
		p5-Syntax-Keyword-Junction>=0:devel/p5-Syntax-Keyword-Junction
TEST_DEPENDS=	p5-Test-Exception>=0.21:devel/p5-Test-Exception

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
