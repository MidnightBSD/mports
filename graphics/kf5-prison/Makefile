PORTNAME=	prison
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	graphics kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	API to produce barcodes

LICENSE=	lgpl

LIB_DEPENDS=	libdmtx.so:graphics/libdmtx \
		libqrencode.so:graphics/libqrencode \
		libZXing.so:textproc/zxing-cpp

USES=		cmake compiler:c++11-lang kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		core declarative gui multimedia network \
		buildtools:build qmake:build testlib:build widgets:build

.include <bsd.port.mk>
