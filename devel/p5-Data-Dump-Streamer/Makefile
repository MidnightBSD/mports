PORTNAME=	Data-Dump-Streamer
PORTVERSION=	3.002
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:YVES
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Stream a highly accurate breadth first data dump in Perl code
WWW=		https://metacpan.org/release/Data-Dump-Streamer

LICENSE=	artistic gpl+
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-PadWalker>=0.99:devel/p5-PadWalker
TEST_DEPENDS=	p5-Algorithm-Diff>=0:devel/p5-Algorithm-Diff

USES=		perl5
USE_PERL5=	configure

CONFIGURE_ARGS=	DDS

post-install:
	${STRIP_CMD} ${PREFIX}/${SITE_ARCH_REL}/auto/Data/Dump/Streamer/Streamer.so

.include <bsd.port.mk>
