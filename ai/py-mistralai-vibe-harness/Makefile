PORTNAME=	mistralai-vibe-harness
PORTVERSION=	0.1.55
CATEGORIES=	ai python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	mistralai_vibe_harness-${PORTVERSION}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Agent runtime and native bindings for Mistral Vibe
WWW=		https://github.com/mistralai/mistral-vibe

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.9<2:devel/py-maturin@${PY_FLAVOR} \
		${LOCALBASE}/llvm21/bin/clang:devel/llvm21 \
		gn:devel/gn \
		ninja:devel/ninja
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}httpx>=0.27:www/py-httpx@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonpatch>=1.33<2:devel/py-jsonpatch@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mcp2>=2.3.0<3:misc/py-mcp2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mistralai>=2.6.0:devel/py-mistralai@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydantic2>=2.12.4<3:devel/py-pydantic2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>=6.0:devel/py-pyyaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}structlog>=24.0:devel/py-structlog@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tenacity>=9.1.4:devel/py-tenacity@${PY_FLAVOR}

USES=		cargo python:3.12-3.14
USE_PYTHON=	autoplist concurrent pep517

# ai/py-mistral-vibe embeds the same V8 and deno_core; keep the two in step.
PATCHDIR=	${.CURDIR}/../py-mistral-vibe/files

CARGO_CARGOTOML=	${WRKSRC}/harness/core/Cargo.toml
CARGO_CARGOLOCK=	${WRKSRC}/harness/core/Cargo.lock
CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no
CARGO_CONFIGURE=	no
V8_DISTDIR=	${CARGO_VENDOR_DIR}/v8-150.3.0
ICUDATA_DIR=	${CARGO_VENDOR_DIR}/deno_core_icudata-0.77.0/src
TEMPORAL_CAPI_DIR=	${CARGO_VENDOR_DIR}/temporal_capi-0.2.4
TEMPORAL_CAPI_LIB=	${WRKDIR}/libtemporal_capi.a
LLVM_PREFIX=	${LOCALBASE}/llvm21
V8_GN_ARGS=	clang_use_chrome_plugins=false \
		fatal_linker_warnings=false \
		is_clang=true \
		use_glib=false \
		use_sysroot=false
MAKE_ENV+=	${CARGO_ENV} MATURIN_NO_INSTALL_RUST=1 \
		V8_FROM_SOURCE=1 \
		GN=${LOCALBASE}/bin/gn NINJA=${LOCALBASE}/bin/ninja \
		LIBCLANG_PATH=${LLVM_PREFIX}/lib CLANG_BASE_PATH=${LLVM_PREFIX} \
		GN_ARGS="${V8_GN_ARGS}"

post-patch:
	@${REINPLACE_CMD} -e 's|%%LLVM_PREFIX%%|${LLVM_PREFIX}|g' \
		${V8_DISTDIR}/build/toolchain/gcc_toolchain.gni
	@${REINPLACE_CMD} -e 's|%%TEMPORAL_CAPI_DIR%%|${TEMPORAL_CAPI_DIR}|g' \
		-e 's|%%TEMPORAL_CAPI_LIB%%|${TEMPORAL_CAPI_LIB}|g' \
		${V8_DISTDIR}/third_party/rust/temporal_capi/BUILD.gn
	@${MKDIR} ${V8_DISTDIR}/third_party/icu/common
	@${CP} ${ICUDATA_DIR}/icudtl.dat ${V8_DISTDIR}/third_party/icu/common/
	@${MKDIR} ${WRKDIR}/.cargo
	@${ECHO_CMD} '[source.crates-io]' > ${WRKDIR}/.cargo/config.toml
	@${ECHO_CMD} 'replace-with = "vendor"' >> ${WRKDIR}/.cargo/config.toml
	@${ECHO_CMD} '[source.vendor]' >> ${WRKDIR}/.cargo/config.toml
	@${ECHO_CMD} 'directory = "${CARGO_VENDOR_DIR}"' >> ${WRKDIR}/.cargo/config.toml

pre-build:
	@${CARGO_CARGO_RUN} rustc --manifest-path ${WRKSRC}/harness/core/Cargo.toml \
		${CARGO_BUILD_ARGS} --package temporal_capi --lib --crate-type staticlib
	@${CP} ${CARGO_TARGET_DIR}/release/libtemporal_capi.a \
		${TEMPORAL_CAPI_LIB}

.include "Makefile.crates"

.include <bsd.port.mk>
