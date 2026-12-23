PORTNAME=	kmediaplayer
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	multimedia kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 plugin interface for media player features

LICENSE=	lgpl

USES=		cmake compiler:c++11-lib gettext kde:5 kfhack qt:5 tar:xz xorg
USE_LDCONFIG=	yes
USE_KDE=	auth codecs completion config configwidgets coreaddons \
		i18n jobwidgets kio parts service solid sonnet textwidgets \
		widgetsaddons windowsystem xmlgui \
		ecm:build
USE_QT=		concurrent core dbus gui network widgets xml \
		buildtools:build qmake:build testlib:build
USE_XORG=	x11

.include <bsd.port.mk>
