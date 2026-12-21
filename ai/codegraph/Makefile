PORTNAME=	codegraph
DISTVERSIONPREFIX=	v
DISTVERSION=	1.6.7
CATEGORIES=	ai devel
MASTER_SITES=	https://github.com/colbymchenry/codegraph/releases/download/${DISTVERSIONPREFIX}${DISTVERSION}/
DISTNAME=	codegraph-linux-x64
DIST_SUBDIR=	${PORTNAME}-${DISTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Local code knowledge graph and MCP server for AI coding agents
WWW=		https://github.com/colbymchenry/codegraph

LICENSE=	mit

# Upstream refuses to run on Node.js >= 25 (V8 wasm JIT crash) and needs
# node:sqlite, so pin the LTS release.
USES=		nodejs:24,run

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	codegraph pkg-message

# The release bundle is platform independent JavaScript and wasm apart from
# the bundled Linux node binary and the optional native extraction kernel
# (a Linux shared object); both are skipped and codegraph falls back to its
# wasm tree-sitter pipeline.
do-install:
	${MKDIR} ${PREFIX}/lib/${PORTNAME}
	cd ${WRKSRC}/lib && ${COPYTREE_SHARE} "dist node_modules package.json" \
		${PREFIX}/lib/${PORTNAME}
	${INSTALL_SCRIPT} ${WRKDIR}/codegraph ${PREFIX}/bin/codegraph

.include <bsd.port.mk>
