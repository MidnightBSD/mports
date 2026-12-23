PORTNAME=	test-unit
PORTVERSION=	3.7.8
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Improved version of Test::Unit bundled in Ruby
WWW=		https://test-unit.github.io/ \
		https://github.com/test-unit/test-unit

LICENSE=	bsd2 python ruby
LICENSE_COMB=	dual
LICENSE_FILE_bsd2=${WRKSRC}/BSDL
LICENSE_FILE_python=	${WRKSRC}/PSFL
LICENSE_FILE_ruby=	${WRKSRC}/COPYING

RUN_DEPENDS=	rubygem-power_assert>=0:devel/rubygem-power_assert

USES=		gem

NO_ARCH=	yes

PLIST_FILES=	bin/test-unit

.include <bsd.port.mk>
