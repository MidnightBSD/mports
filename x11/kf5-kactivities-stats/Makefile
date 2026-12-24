PORTNAME=	kactivities-stats
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11 kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 statistics for activities

LICENSE=	lgpl

BUILD_DEPENDS=	${LOCALBASE}/include/boost/range/algorithm.hpp:devel/boost-libs

USES=		cmake compiler:c++11-lib kde:5 kfhack pathfix qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	activities config \
		ecm:build
USE_QT=		core dbus sql \
		buildtools:build qmake:build

.include <bsd.port.mk>
