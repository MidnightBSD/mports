PORTNAME=	conmon
DISTVERSIONPREFIX=	v
DISTVERSION=	2.2.1
CATEGORIES=	sysutils

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	OCI container runtime monitor
WWW=		https://github.com/containers/conmon

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		go-md2man:textproc/go-md2man
LIB_DEPENDS=	libglib-2.0.so:devel/glib20

USES=		gmake go:no_targets pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	containers

FAKE_MAKEARGS+=	PREFIX=${TRUE_PREFIX}

.include <bsd.port.mk>
