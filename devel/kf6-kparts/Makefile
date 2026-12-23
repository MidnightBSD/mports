PORTNAME=	kparts
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Plugin framework for user interface components
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gettext gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	colorscheme completion config configwidgets coreaddons i18n \
		jobwidgets kio service solid widgetsaddons xmlgui \
		ecm:build
USE_QT=		base

.include <bsd.port.mk>
