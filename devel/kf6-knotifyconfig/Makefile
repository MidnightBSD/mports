PORTNAME=	knotifyconfig
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Configuration system for KNotify
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

LIB_DEPENDS=	libcanberra.so:audio/libcanberra

USES=		cmake gettext gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	completion config coreaddons i18n jobwidgets kio notifications \
		phonon service solid widgetsaddons xmlgui \
		ecm:build
USE_QT=		base

.include <bsd.port.mk>
