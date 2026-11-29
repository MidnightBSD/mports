PKGNAMESUFFIX=	-guanyinma

COMMENT=	Guanyinma support for gcin

LICENSE=	mit

USES=		cmake gnome pkgconfig sqlite:port tar:xz

LIB_DEPENDS=	libgcin-im-client.so:chinese/gcin \
		libjson-c.so:devel/json-c

USE_GITHUB=	nodefault
GH_TUPLE=	polobread:KeyKey:v1.5.0:keykey/keykey
USE_GNOME=	glib20 gtk30

MASTERDIR=	${.CURDIR}/../../chinese/gcin
FILESDIR=	${.CURDIR}/files
PLIST=		${.CURDIR}/pkg-plist
DISTINFO_FILE=	${.CURDIR}/distinfo

BUILD_GCIN_LIST=	guanyinma
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
ALL_TARGET=	guanyinma-module
# gcin's CMakeLists expects cargo's output in <target-dir>/release, so do
# not pass the explicit CARGO_BUILD_TARGET (it adds a <triple>/ level).
MAKE_ENV+=	${CARGO_ENV:NCARGO_BUILD_TARGET=*}

CARGO_CARGOLOCK=	${WRKSRC}/keykey/Source/Guanyinma/Cargo.lock
CARGO_CARGOTOML=	${WRKSRC}/keykey/Source/Guanyinma/Cargo.toml
CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no

GYM_SRC=	${WRKSRC}/keykey

do-install:
	@${MKDIR} ${PREFIX}/lib/gcin ${PREFIX}/share/gcin/guanyinma \
		${PREFIX}/share/icons/gcin
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/modules/guanyinma-module.so \
		${PREFIX}/lib/gcin
	${INSTALL_DATA} \
		${GYM_SRC}/Source/Distributions/Takao/CookedDatabase/KeyKey.db \
		${PREFIX}/share/gcin/guanyinma
	${INSTALL_DATA} ${FILESDIR}/guanyinma.png \
		${PREFIX}/share/icons/gcin/guanyinma.png

.include "${.CURDIR}/Makefile.crates"
.include "${MASTERDIR}/Makefile"
