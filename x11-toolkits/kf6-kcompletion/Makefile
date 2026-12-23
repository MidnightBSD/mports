PORTNAME=	kcompletion
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11-toolkits kde kde-frameworks

COMMENT=	Powerful completion framework
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	codecs config widgetsaddons \
		ecm:build
USE_QT=		base

.include <bsd.port.mk>
