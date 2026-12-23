PORTNAME=	syntax-highlighting
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	textproc kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 syntax highlighting engine for structured text and code

LICENSE=	lgpl

USES=		cmake compiler:c++11-lib kde:5 kfhack perl5 qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		core declarative gui network \
		buildtools:build linguisttools:build testlib:build qmake:build

CMAKE_ARGS=	-DCMAKE_DISABLE_FIND_PACKAGE_Qt5XmlPatterns=TRUE

.include <bsd.port.mk>
