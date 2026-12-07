PORTNAME=	gitty
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.1
CATEGORIES=	devel

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Smart terminal helper for git projects

PORTSCOUT=	limit:^0\.[0-9]\. site:https://github.com/muesli/gitty/releases

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
USE_GITHUB=	yes
GH_ACCOUNT=	muesli

.include "${.CURDIR}/Makefile.deps"

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
