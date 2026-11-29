PKGNAMESUFFIX=	-qt5

COMMENT=	Qt5 support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libgcin-im-client.so:chinese/gcin

USE_QT=		qdbus qmake:build buildtools:build core gui

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	qt5
CMAKE_ARGS=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
ALL_TARGET=	qt5-im

do-install:
	@${MKDIR} ${QT_PLUGINDIR}/platforminputcontexts
	${INSTALL_PROGRAM} \
		${BUILD_WRKSRC}/qt5-im/libgcinplatforminputcontextplugin.so \
		${QT_PLUGINDIR}/platforminputcontexts

.include "${MASTERDIR}/Makefile"
