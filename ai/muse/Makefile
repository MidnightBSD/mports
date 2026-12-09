PORTNAME=	muse
DISTVERSION=	1.4.28-R10562.1
PORTREVISION=	1
CATEGORIES=	ai linux
MASTER_SITES=	https://lookaside.facebook.com/lookaside/muse/download/?channel=muse&version=${DISTVERSION}&file=
DISTFILES=	muse-x86-linux
DIST_SUBDIR=	${PORTNAME}/${DISTVERSION}
EXTRACT_ONLY=
# The download URL ends in a query string, so name the output explicitly.
FETCH_BEFORE_ARGS=	-o ${DISTFILES}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Meta Muse Code agentic coding CLI (via Linux emulation)
WWW=		https://meta.ai/

LICENSE=	MUSE
LICENSE_NAME=	Meta Muse Code Terms of Service
LICENSE_TEXT=	Muse Code is proprietary software distributed by Meta \
		Platforms, Inc.  Its use is governed by Meta's terms of service.
LICENSE_PERMS=	no-dist-mirror no-dist-sell no-pkg-mirror no-pkg-sell auto-accept

RESTRICTED=	Redistribution terms are unknown

USES=		linux:rl9
USE_LINUX=	base

ONLY_FOR_ARCHS=		amd64
ONLY_FOR_ARCHS_REASON=	Only Linux x86_64 binary is supported by this port

NO_BUILD=	yes
NO_WRKSUBDIR=	yes

# Upstream ships a static binary without a Linux ELF brand or ABI note;
# brand it so it runs without kern.elf64.fallback_brand set.
post-extract:
	${CP} ${DISTDIR}/${DIST_SUBDIR}/muse-x86-linux ${WRKSRC}/muse
	${BRANDELF} -t Linux ${WRKSRC}/muse

# Upstream's self-updating launcher script is not installed; the binary has
# no updater of its own, so updates come through mports.
do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/muse ${PREFIX}/bin/muse

.include <bsd.port.mk>
