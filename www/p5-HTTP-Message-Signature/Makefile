PORTNAME=	HTTP-Message-Signature
PORTVERSION=	0.2.1
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:RRWO
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-v${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Verify HTTP Message Signatures
WWW=		https://metacpan.org/dist/HTTP-Message-Signature

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-CryptX>=0:security/p5-CryptX \
		p5-HTTP-Message>=6.41:www/p5-HTTP-Message \
		p5-HTTP-libsfparse>=0.0.9:www/p5-HTTP-libsfparse \
		p5-Hash-Ordered>=0:devel/p5-Hash-Ordered \
		p5-JSON>=0:converters/p5-JSON \
		p5-libwww>=0:www/p5-libwww \
		p5-Moo>=0:devel/p5-Moo \
		p5-PerlX-Maybe>=0:devel/p5-PerlX-Maybe \
		p5-Plack>=0:www/p5-Plack \
		p5-Ref-Util>=0:devel/p5-Ref-Util \
		p5-String-Util>=0:textproc/p5-String-Util \
		p5-Syntax-Keyword-Match>=0:devel/p5-Syntax-Keyword-Match \
		p5-Type-Tiny>=0:devel/p5-Type-Tiny \
		p5-Types-URI>=0:devel/p5-Types-URI \
		p5-URI>=0:net/p5-URI \
		p5-namespace-autoclean>=0:devel/p5-namespace-autoclean
TEST_DEPENDS=	p5-JSON-MaybeXS>=0:converters/p5-JSON-MaybeXS \
		p5-Path-Tiny>=0:devel/p5-Path-Tiny

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	yes

.include <bsd.port.mk>
