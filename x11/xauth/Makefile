PORTNAME=	xauth
PORTVERSION=	1.1.5
CATEGORIES=	x11

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X authority file utility

LICENSE=	XAUTH_OPEN_GROUP
LICENSE_NAME=	MIT Open Group variant
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

TEST_DEPENDS=	cmdtest:devel/py-cmdtest

USES=		shebangfix tar:xz xorg xorg-cat:app
USE_XORG=	x11 xau xext xmuu
INSTALL_TARGET=	install-strip
TEST_TARGET=	check
SHEBANG_FILES=	${WRKSRC}/tests/*.script
SHEBANG_LANG=	nobash
nobash_OLD_CMD=	/bin/bash
nobash_CMD=	/bin/sh

PLIST_FILES=	bin/xauth share/man/man1/xauth.1.gz

.include <bsd.port.mk>
