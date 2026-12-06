PORTNAME=	libc6-shim
DISTVERSION=	20261019
CATEGORIES=	emulators

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	ABI-compatible glibc shim library
WWW=		https://github.com/shkhln/libc6-shim

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64

LIB_DEPENDS=	libepoll-shim.so:devel/libepoll-shim
RUN_DEPENDS=	libepoll-shim-i386>=0:devel/libepoll-shim@i386

USES=	ruby
USE_GITHUB=	yes
GH_ACCOUNT=	shkhln

PORTSCOUT=	ignore:1

post-patch:
	${REINPLACE_CMD} -e 's|../icds|../${DATADIR_REL}/icds|' \
		${WRKSRC}/bin/nv-sglrun
	${REINPLACE_CMD} -e 's|../lib64|../lib/${PORTNAME}|' \
			 -e 's|../lib32|../lib32/${PORTNAME}|' \
		${WRKSRC}/bin/c6-shim-env

do-install:
	${MKDIR} ${PREFIX}/lib/${PORTNAME} \
		 ${PREFIX}/lib32/${PORTNAME} \
		 ${DATADIR}/icds/ocl \
		 ${DATADIR}/icds/vk
	${INSTALL_SCRIPT} \
		${WRKSRC}/bin/c6-shim-env \
		${WRKSRC}/bin/c6-shim-run-exe \
		${WRKSRC}/bin/nv-sglrun \
		${PREFIX}/bin
	${LN} -s c6-shim-env ${PREFIX}/bin/with-glibc-shim
	${INSTALL_LIB} \
		${WRKSRC}/build/lib64/libc6*.so \
		${PREFIX}/lib/${PORTNAME}
	${INSTALL_LIB} \
		${WRKSRC}/build/lib32/libc6*.so \
		${PREFIX}/lib32/${PORTNAME}
	${INSTALL_DATA} \
		${WRKSRC}/icds/ocl/nv.icd \
		${DATADIR}/icds/ocl
	${INSTALL_DATA} \
		${WRKSRC}/icds/vk/nv.json \
		${DATADIR}/icds/vk

.include <bsd.port.mk>
