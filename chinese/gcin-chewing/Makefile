PKGNAMESUFFIX=	-chewing

COMMENT=	Chewing support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libchewing.so:chinese/libchewing \
		libgcin-im-client.so:chinese/gcin

USE_GNOME=	glib20 gtk30

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	chewing
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON \
		-DGCIN_USE_CHEWING:BOOL=ON
ALL_TARGET=	chewing-module

do-install:
	@${MKDIR} ${PREFIX}/lib/gcin
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/modules/chewing-module.so \
		${PREFIX}/lib/gcin

.include "${MASTERDIR}/Makefile"
