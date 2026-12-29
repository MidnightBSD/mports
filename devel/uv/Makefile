PORTNAME=	uv
DISTVERSION=	0.11.16
PORTREVISION=	3
CATEGORIES=	devel

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Extremely fast Python package installer and resolver, written in Rust
WWW=		https://astral.sh/ \
		https://docs.astral.sh/uv/ \
		https://github.com/astral-sh/uv

LICENSE=	Apache-2.0 mit
LICENSE_COMB=	dual
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_mit=	${WRKSRC}/LICENSE-MIT

BROKEN_i386=	compilation of the libopenssl_sys crate fails

LIB_DEPENDS=	libgit2.so:devel/libgit2 \
		libssh2.so:security/libssh2 \
		libzstd.so:archivers/zstd

USES=		cargo gmake localbase perl5 pkgconfig
USE_PERL5=	build

BUILD_DEPENDS=	${RUST_DEFAULT}>=1.93.0:lang/${RUST_DEFAULT}

USE_GITHUB=	yes
GH_ACCOUNT=	astral-sh

OPENSSLINC=	/usr/include
OPENSSLLIB=	/usr/lib

RUSTFLAGS+=	-C link-args=-Wl,-rpath=${LOCALBASE}/lib
CARGO_INSTALL=	no

# bin/uv-build is the PEP 517 backend helper and belongs to devel/py-uv-build,
# which is versioned independently of uv; installing it here made the two
# packages overwrite each other's file.
PROGS=		uv \
		uvx \
		uv-globfilter

PLIST_FILES=	${PROGS:S/^/bin\//}

PORTSCOUT=	limit:.*\..*$$ # prevent tags like perma-39

.include <bsd.port.pre.mk>

.if ${ARCH:Marmv?}
LTO_UNSAFE=	yes
CARGO_ENV+=	CARGO_PROFILE_RELEASE_LTO=false
.endif

post-patch:
	@${REINPLACE_CMD} -e 's|/etc/uv|${PREFIX}/etc/uv|g' \
		-e 's|/etc/xdg|${PREFIX}/etc/xdg|g' \
		${WRKSRC}/crates/uv-dirs/src/lib.rs \
		${WRKSRC}/crates/uv-settings/src/settings.rs

do-install:
# workaround for error: found a virtual manifest at `xx` instead of a package manifest
	@${MKDIR} ${PREFIX}/bin
.for p in ${PROGS}
	${INSTALL_PROGRAM} \
		${CARGO_TARGET_DIR}/release/${p} \
		${PREFIX}/bin
.endfor

.include <bsd.port.post.mk>
