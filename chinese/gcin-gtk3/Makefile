PKGNAMESUFFIX=	-gtk3

COMMENT=	Gtk3 support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libgcin-im-client.so:chinese/gcin \
		libX11.so:x11/libX11

USE_GNOME=	gtk30

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	gtk3
CMAKE_ARGS=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
ALL_TARGET=	gtk3-im

do-install:
	@${MKDIR} ${PREFIX}/lib/gtk-3.0/immodules
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/gtk3-im/im-gcin.so \
		${PREFIX}/lib/gtk-3.0/immodules

.include "${MASTERDIR}/Makefile"
