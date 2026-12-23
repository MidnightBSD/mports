PORTNAME=	kbookmarks
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Bookmarks management library
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	colorscheme config configwidgets coreaddons widgetsaddons \
		ecm:build
USE_QT=		base

.include <bsd.port.mk>
