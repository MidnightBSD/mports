PORTNAME=	podman
DISTVERSIONPREFIX=	v
DISTVERSION=	5.8.10
CATEGORIES=	sysutils

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Manage Pods, Containers and Container Images
WWW=		https://podman.io/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		ggrep:textproc/gnugrep \
		go-md2man:textproc/go-md2man \
		gsed:textproc/gsed
LIB_DEPENDS=	libgpgme.so:security/gpgme
RUN_DEPENDS=	conmon:sysutils/conmon \
		containernetworking-plugins>=0:net/containernetworking-plugins \
		container-libs-common>=0:sysutils/containers-common \
		ocijail:sysutils/ocijail

USES=		gmake go:1.26+,no_targets pkgconfig python:build shebangfix
USE_GITHUB=	yes
GH_ACCOUNT=	podman-container-tools
USE_RC_SUBR=	podman podman_service

SHEBANG_FILES=	${WRKSRC}/hack/markdown-preprocess
MAKE_ARGS=	SHELL=${LOCALBASE}/bin/bash
MAKE_ENV+=	GOFLAGS=-buildvcs=false GOTOOLCHAIN=local
FAKE_MAKEARGS+=	PREFIX=${TRUE_PREFIX}

INSTALL_TARGET=	install install.completions

.include <bsd.port.mk>
