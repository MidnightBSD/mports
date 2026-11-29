PKGNAMESUFFIX=	-anthy

COMMENT=	Anthy support for gcin

LICENSE=	lgpl2.1

BUILD_DEPENDS=	${LOCALBASE}/include/anthy-unicode-1.0/anthy/anthy.h:japanese/anthy-unicode
LIB_DEPENDS=	libanthy-unicode.so:japanese/anthy-unicode \
		libgcin-im-client.so:chinese/gcin

USE_GNOME=	glib20 gtk30

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	anthy
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
MAKE_ENV+=	ANTHY_CFLAGS=-I${LOCALBASE}/include/anthy-unicode-1.0
ALL_TARGET=	anthy-module

do-install:
	@${MKDIR} ${PREFIX}/lib/gcin
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/modules/anthy-module.so \
		${PREFIX}/lib/gcin

.include "${MASTERDIR}/Makefile"
