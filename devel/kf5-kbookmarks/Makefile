PORTNAME=	kbookmarks
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 library for bookmarks and the XBEL format

LICENSE=	bsd3 lgpl2.1+
LICENSE_COMB=	multi

USES=		cmake compiler:c++11-lib kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	auth codecs config configwidgets coreaddons \
		widgetsaddons xmlgui \
		ecm:build
USE_QT=		core dbus gui linguisttools widgets xml \
		buildtools:build qmake:build

.include <bsd.port.mk>
