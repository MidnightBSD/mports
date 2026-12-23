PORTNAME=	kuserfeedback
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	sysutils kde kde-frameworks

COMMENT=	Framework for collecting feedback from application users
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		bison cmake gl kde:6 qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		base charts declarative svg tools

CMAKE_BOOL_OFF=		ENABLE_PHP ENABLE_PHP_UNIT

.include <bsd.port.mk>
