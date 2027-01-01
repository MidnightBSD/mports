PORTNAME=	go-yq
DISTVERSIONPREFIX=	v
DISTVERSION=	4.54.3
CATEGORIES=	textproc

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Portable command-line YAML, JSON, TOML, INI, XML, CSV, HCL processor
WWW=		https://github.com/mikefarah/yq

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
GO_MODULE=	github.com/mikefarah/yq/v4
GO_TARGET=	.:yq

CONFLICTS_INSTALL=	yq

PLIST_FILES=	bin/yq

.include <bsd.port.mk>
