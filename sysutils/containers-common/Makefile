PORTNAME=	container-libs-common
DISTVERSIONPREFIX=	v
DISTVERSION=	0.67.2
CATEGORIES=	sysutils
MASTER_SITES=	https://github.com/podman-container-tools/container-libs/archive/refs/tags/common/v${DISTVERSION}/:libs \
		https://github.com/podman-container-tools/skopeo/archive/refs/tags/:skopeo
DISTFILES=	v${DISTVERSION}.tar.gz:libs \
		v${SKOPEOVERSION}.tar.gz:skopeo
DIST_SUBDIR=	${PORTNAME}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Common manpages and config files for podman and buildah
WWW=		https://github.com/podman-container-tools/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/common/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		curl:ftp/curl \
		go-md2man:textproc/go-md2man

USES=		gmake

NO_ARCH=	yes

SKOPEOVERSION=	1.22.3

post-patch:
	${SED} -I '' /golangci/d ${WRKSRC}/storage/Makefile
	${SED} -I '' -Ee s/go-md2man../go-md2man/ ${WRKSRC}/storage/Makefile

do-build:
	${GMAKE} -C ${WRKSRC}/common/docs

do-install:
	${MKDIR} ${PREFIX}/etc/containers/certs.d
	${MKDIR} ${PREFIX}/etc/containers/hooks.d
	${MKDIR} ${PREFIX}/etc/containers/registries.d
	${INSTALL_DATA} ${WRKSRC}/image/default-policy.json \
		${PREFIX}/etc/containers/policy.json.sample
# Temporary until https://github.com/containers/common/pull/1199 propagates to podman and buildah
	${INSTALL_DATA} ${PATCHDIR}/containers.conf \
		${PREFIX}/etc/containers/containers.conf.sample
	${INSTALL_DATA} ${WRKSRC}/storage/storage.conf-freebsd \
		${PREFIX}/etc/containers/storage.conf.sample
	${INSTALL_DATA} ${WRKSRC}/image/registries.conf \
		${PREFIX}/etc/containers/registries.conf.sample
	${GMAKE} -C ${WRKSRC}/common/docs PREFIX=${TRUE_PREFIX} DESTDIR=${FAKE_DESTDIR} install
	${GMAKE} -C ${WRKSRC}/image PREFIX=${PREFIX} install-docs
	${GMAKE} -C ${WRKSRC}/storage/docs GOMD2MAN=${LOCALBASE}/bin/go-md2man \
		containers-storage.conf.5
	${INSTALL_MAN} ${WRKSRC}/storage/docs/containers-storage.conf.5 ${PREFIX}/share/man/man5

.include <bsd.port.mk>
