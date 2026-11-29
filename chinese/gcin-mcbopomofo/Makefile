PKGNAMESUFFIX=	-mcbopomofo

COMMENT=	Mcbopomofo support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libfmt.so:devel/libfmt \
		libgcin-im-client.so:chinese/gcin \
		libicui18n.so:devel/icu \
		libintl.so:devel/gettext-runtime \
		libjson-c.so:devel/json-c

USE_GITHUB=	nodefault
GH_TUPLE=	openvanilla:fcitx5-mcbopomofo:faa4972:mcb/mcbopomofo-src
USE_GNOME=	glib20 gtk30

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist
DISTINFO_FILE=	${.CURDIR}/distinfo

BUILD_GCIN_LIST=	mcbopomofo
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
ALL_TARGET=	mcbopomofo-module

MCB_SRC=	${WRKSRC}/mcbopomofo-src/data
MCB_DATA=	${PREFIX}/share/gcin/mcbopomofo/data

do-install:
	@${MKDIR} ${PREFIX}/lib/gcin ${MCB_DATA} ${PREFIX}/share/icons/gcin
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/modules/mcbopomofo-module.so \
		${PREFIX}/lib/gcin
.for f in data data-plain-bpmf associated-phrases-v2 bpmfvs-pua bpmfvs-variants
	${INSTALL_DATA} ${MCB_SRC}/${f}.txt ${MCB_DATA}/mcbopomofo-${f}.txt
.endfor
	${INSTALL_DATA} ${MCB_SRC}/dictionary_service.json \
		${MCB_DATA}/mcbopomofo-dictionary-service.json
	${INSTALL_DATA} ${MCB_SRC}/32x32/apps/fcitx_mcbopomofo.png \
		${PREFIX}/share/icons/gcin/mcbopomofo.png

.include "${MASTERDIR}/Makefile"
