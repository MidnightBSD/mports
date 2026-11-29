PKGNAMESUFFIX=	-gtk4

COMMENT=	Gtk4 support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libgcin-im-client.so:chinese/gcin

USE_GNOME=	gtk40

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	gtk4
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
ALL_TARGET=	gtk4-im

do-install:
	@${MKDIR} ${PREFIX}/lib/gtk-4.0/immodules
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/gtk4-im/libim-gcin.so \
		${PREFIX}/lib/gtk-4.0/immodules

.include "${MASTERDIR}/Makefile"
