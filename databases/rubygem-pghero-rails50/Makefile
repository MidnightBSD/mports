PORTNAME=	pghero
PORTVERSION=	2.8.3
CATEGORIES=	databases rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-rails50

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Performance dashboard for Postgres

PORTSCOUT=	limit:^2\.
WWW=		https://github.com/ankane/pghero

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	rubygem-activerecord50>=5:databases/rubygem-activerecord50

USES=		cpe gem

NO_ARCH=	yes

CPE_VENDOR=	pghero_project

.include <bsd.port.mk>
