PORTNAME=	slang
DISTVERSIONPREFIX=	v
DISTVERSION=	2026.18.2
PORTREVISION=	1
CATEGORIES=	graphics
MASTER_SITES=	https://github.com/shader-slang/slang/releases/download/${DISTVERSIONPREFIX}${DISTVERSION}/
PKGNAMEPREFIX=	linux-
DISTNAME=	${PORTNAME}-${DISTVERSION}-linux-${ARCH:S,amd64,x86_64,}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Making it easier to work with shaders (Linux release)
WWW=		https://shader-slang.com/

LICENSE=	Apache-2.0 bsd2 bsd3 BSL-1.0 CC-BY-4.0 CC0-1.0 gpl3 \
		LLVM_EXCEPTION mit ncsa unlicense
LICENSE_COMB=	multi
LICENSE_NAME_LLVM_EXCEPTION=	LLVM Exceptions to the Apache 2.0 License
LICENSE_FILE_LLVM_EXCEPTION=	${WRKSRC}/LICENSES/LLVM-exception.txt
LICENSE_PERMS_LLVM_EXCEPTION=	dist-mirror dist-sell pkg-mirror pkg-sell \
				auto-accept

ONLY_FOR_ARCHS=	aarch64 amd64

USES=		linux:rl9
USE_LINUX=	base

CONFLICTS_INSTALL=	libslang2

NO_BUILD=	yes
NO_WRKSUBDIR=	yes

DISTINFO_FILE=	${.CURDIR}/distinfo.${ARCH}

PLIST_SUB=	LINUXBASE=${LINUXBASE_REL} \
		ONLY_AMD64=${"${ARCH:Mamd64}" != "":?"":"@comment "}
PORTDOCS=	*

OPTIONS_DEFINE=	DOCS

do-install:
	(cd ${WRKSRC}/bin && \
		${COPYTREE_BIN} . ${PREFIX}/bin)
.for dir in include lib share/slang
	(cd ${WRKSRC}/${dir} && \
		${COPYTREE_SHARE} . ${PREFIX}/${dir})
.endfor
	${MKDIR} ${LINUXBASE}/etc/ld.so.conf.d \
		${LINUXBASE}/opt/mports-slang/lib
	${ECHO_CMD} /opt/mports-slang/lib > \
		${LINUXBASE}/etc/ld.so.conf.d/mports-slang.conf
	for lib in ${WRKSRC}/lib/*.so*; do \
		${LN} -s ${TRUE_PREFIX}/lib/$${lib##*/} \
			${LINUXBASE}/opt/mports-slang/lib/$${lib##*/}; \
	done

do-install-DOCS-on:
	${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}
	(cd ${WRKSRC}/share/doc/slang && \
		${COPYTREE_SHARE} . ${FAKE_DESTDIR}${DOCSDIR})

.include <bsd.port.mk>
