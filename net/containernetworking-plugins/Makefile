PORTNAME=	containernetworking-plugins
DISTVERSIONPREFIX=	freebsd-v
DISTVERSION=	0.6
CATEGORIES=	net

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Networking plugins for container networking support
WWW=		https://www.cni.dev/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash

USES=		go:no_targets

USE_GITHUB=	yes
GH_ACCOUNT=	dfr
GH_PROJECT=	plugins
GH_TUPLE=	golang:sys:v0.6.0:sys

pre-patch:
	${RM} -r ${WRKSRC}/vendor/golang.org/x/sys
	${LN} -s ${WRKDIR}/sys-* ${WRKSRC}/vendor/golang.org/x/sys

do-build:
	cd ${WRKSRC} && ${SETENV} XDG_CACHE_HOME=${WRKDIR}/.cache GO=${GO_CMD} ./build_freebsd.sh

do-install:
	${MKDIR} ${PREFIX}/libexec/cni
	${MKDIR} ${PREFIX}/etc/containers
	cd ${WRKSRC} && ${INSTALL_PROGRAM} bin/* ${PREFIX}/libexec/cni
	${INSTALL_DATA} files/pf.conf.sample ${PREFIX}/etc/containers

.include <bsd.port.mk>
