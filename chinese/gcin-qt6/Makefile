PKGNAMESUFFIX=	-qt6

COMMENT=	Qt6 support for gcin

LICENSE=	lgpl2.1

LIB_DEPENDS=	libgcin-im-client.so:chinese/gcin

USE_CXXSTD=	c++11
USE_QT=		base

MASTERDIR=	${.CURDIR}/../../chinese/gcin
PLIST=		${.CURDIR}/pkg-plist

BUILD_GCIN_LIST=	qt6
CMAKE_ARGS+=	-DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=ON
ALL_TARGET=	qt6-im

do-install:
	@${MKDIR} ${QT_PLUGINDIR}/platforminputcontexts
	${INSTALL_PROGRAM} \
		${BUILD_WRKSRC}/qt6-im/libgcinplatforminputcontextplugin.so \
		${QT_PLUGINDIR}/platforminputcontexts

.include "${MASTERDIR}/Makefile"
