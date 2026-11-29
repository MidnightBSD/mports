PKGNAMESUFFIX=	-gtk2

COMMENT=	Gtk2 support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libgcin-im-client.so:chinese/gcin \
		libX11.so:x11/libX11

USE_GNOME=	gtk20

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	gtk2
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON \
		-DGCIN_USE_GTK2_IM:BOOL=ON
ALL_TARGET=	gtk-im

do-install:
	@${MKDIR} ${PREFIX}/lib/gtk-2.0/immodules
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/gtk-im/im-gcin.so \
		${PREFIX}/lib/gtk-2.0/immodules

.include "${MASTERDIR}/Makefile"
