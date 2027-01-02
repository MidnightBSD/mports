PORTNAME=	ziina
DISTVERSIONPREFIX=	v
DISTVERSION=	0.3.2
CATEGORIES=	net

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Instant terminal sharing using Zellij
WWW=		https://github.com/ziinaio/zmate

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE.md

RUN_DEPENDS=	zellij:sysutils/zellij

USES=		go:1.24+,modules

GO_MODULE=	github.com/ziinaio/zmate
GO_TARGET=	.:zmate

PLIST_FILES=	bin/zmate \
		bin/ziina

post-install:
	${LN} -s zmate ${PREFIX}/bin/ziina

.include <bsd.port.mk>
