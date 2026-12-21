PORTNAME=	wuffs
DISTVERSIONPREFIX=	v
DISTVERSION=	0.3.5
CATEGORIES=	graphics

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Wrangling Untrusted File Formats Safely
WWW=		https://github.com/google/wuffs

LICENSE=	Apache-2.0 mit
LICENSE_COMB=	dual
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_mit=		${WRKSRC}/LICENSE-MIT

USE_GITHUB=	yes
GH_ACCOUNT=	google
GH_PROJECT=	wuffs-mirror-release-c

NO_BUILD=	yes
NO_ARCH=	yes
NO_TEST=	yes

PLIST_FILES=	include/wuffs/wuffs-v0.3.c

do-install:
	@${MKDIR} ${PREFIX}/include/wuffs
	${INSTALL_DATA} ${WRKSRC}/release/c/wuffs-v0.3.c ${PREFIX}/include/wuffs

.include <bsd.port.mk>
