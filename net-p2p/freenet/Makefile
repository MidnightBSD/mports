PORTNAME=	freenet
DISTVERSION=	1.0.2
CATEGORIES=	net-p2p
MASTER_SITES=	CRATESIO
# XXX Teach USES=cargo to have proper default
DISTFILES=	${CARGO_DIST_SUBDIR}/${DISTNAME}${CARGO_CRATE_EXT}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Peer-to-peer platform for decentralized applications
WWW=		https://freenet.org/

LICENSE=	agpl
LICENSE_FILE=	${WRKSRC}/LICENSE.md

ONLY_FOR_ARCHS=		amd64

LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cargo
USE_RC_SUBR=	freenet
SUB_FILES=	pkg-message

USERS=		freenet
GROUPS=		freenet

# The mports LTO settings also build with panic="abort".  The node relies on
# catch_unwind to contain panics in its WASM runtime, and leaves QUIC off
# without it.
LTO_UNSAFE=	yes

# Upstream's self-updater cannot install anything here, and it must not try.
# A "dirty" build turns it off for every invocation; updates come from mport.
CARGO_ENV+=	FREENET_GIT_IS_DIRTY=true
# build.rs looks for a git work tree even when building from a crate; keep it
# from finding the ports tree that contains WRKSRC.
CARGO_ENV+=	GIT_CEILING_DIRECTORIES=${WRKDIR}

PLIST_FILES=	bin/freenet \
		"@dir(freenet,freenet,750) /var/db/freenet" \
		"@dir(freenet,freenet,750) /var/log/freenet"

.include <bsd.port.mk>
