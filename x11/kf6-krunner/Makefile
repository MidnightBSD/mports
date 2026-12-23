PORTNAME=	krunner
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11 kde kde-frameworks

COMMENT=	Framework for providing different actions given a string query
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gettext gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	config coreaddons i18n itemmodels windowsystem \
		ecm:build
USE_QT=		base declarative

.include <bsd.port.mk>
