PORTNAME=	Class-XSAccessor
PORTVERSION=	1.27
PORTEPOCH=	1
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SMUELLER
PKGNAMEPREFIX=	p5-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Generate fast XS accessors without runtime compilation
WWW=		https://metacpan.org/release/Class-XSAccessor

LICENSE=	artistic gpl+
LICENSE_COMB=	dual

USES=		perl5
USE_PERL5=	configure

PORTSCOUT=	limit:^[0-9\.]*$$

post-install:
	${STRIP_CMD} ${PREFIX}/${SITE_ARCH_REL}/auto/Class/XSAccessor/XSAccessor.so

.include <bsd.port.mk>
