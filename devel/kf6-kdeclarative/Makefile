PORTNAME=	kdeclarative
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Integration of QML and KDE work spaces
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gettext gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	config globalaccel guiaddons i18n widgetsaddons \
		ecm:build
USE_QT=		base declarative shadertools

.include <bsd.port.mk>
