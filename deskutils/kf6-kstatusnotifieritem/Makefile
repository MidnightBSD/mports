PORTNAME=	kstatusnotifieritem
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	deskutils kde kde-frameworks

COMMENT=	Implementation of Status Notifier Items
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gl kde:6 kfhack qt:6 tar:xz xorg
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	windowsystem \
		ecm:build
USE_QT=		base
USE_XORG=	x11

CMAKE_OFF=	BUILD_PYTHON_BINDINGS

.include <bsd.port.mk>
