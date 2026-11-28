PORTNAME=	auto-tw-l10n
PORTVERSION=	1.16
CATEGORIES=	chinese

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Automatic localization for Traditional Chinese locale
WWW=		https://github.com/BSDTW/auto-tw-l10n

LICENSE=	AUTOTWL10N
LICENSE_NAME=	auto-tw-l10n (no license stated by the author)
LICENSE_TEXT=	The upstream project (BSDTW/auto-tw-l10n) ships no license file or\
		license statement for these configuration templates.
LICENSE_PERMS=	dist-mirror pkg-mirror auto-accept

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	pkg-message

USE_GITHUB=	yes
GH_ACCOUNT=	BSDTW

do-install:
	${MKDIR} ${PREFIX}/share/skel/zh_TW.UTF-8/
	${INSTALL_DATA} ${WRKSRC}/* ${PREFIX}/share/skel/zh_TW.UTF-8/

.include <bsd.port.mk>
