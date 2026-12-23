PORTNAME=	kjobwidgets
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11-toolkits kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 widgets for tracking KJob instance

LICENSE=	lgpl

USES=		cmake compiler:c++11-lib kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	coreaddons widgetsaddons \
		ecm:build
USE_QT=		core dbus gui linguisttools widgets x11extras \
		buildtools:build qmake:build

.include <bsd.port.mk>
