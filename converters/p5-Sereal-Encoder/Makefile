PORTNAME=	Sereal-Encoder
PORTVERSION=	7.012
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:YVES
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Perl module for fast, powerful binary serialization (encoder)
WWW=		https://metacpan.org/pod/Sereal::Encoder

LICENSE=	artistic gpl+
LICENSE_COMB=	dual

BUILD_DEPENDS=	p5-Devel-CheckLib>=1.16:devel/p5-Devel-CheckLib
BUILD_RUN_DEPENDS=	p5-Sereal-Decoder>=${PORTVERSION}:converters/p5-Sereal-Decoder
LIB_DEPENDS=	libzstd.so:archivers/zstd
TEST_DEPENDS=	p5-Test-Deep>=0:devel/p5-Test-Deep \
		p5-Test-Differences>=0,1:devel/p5-Test-Differences \
		p5-Test-LongString>=0:devel/p5-Test-LongString \
		p5-Test-Warn>=0:devel/p5-Test-Warn

USES=		perl5
USE_PERL5=	configure

CONFIGURE_ENV=	NO_ASM=no USE_UNALIGNED=no
MAKE_ENV=	PASTHRU_DEFINE="-I${LOCALBASE}/include"
MAKE_JOBS_UNSAFE=	yes

PORTSCOUT=	limit:^[0-9\.]*$$

post-install:
	${STRIP_CMD} ${FAKE_DESTDIR}${TRUE_PREFIX}/${SITE_ARCH_REL}/auto/Sereal/Encoder/Encoder.so

.include <bsd.port.mk>
