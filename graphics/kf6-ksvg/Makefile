PORTNAME=	ksvg
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	graphics kde kde-frameworks

COMMENT=	Components for handling SVGs
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gl kde:6 kfhack qt:6 tar:xz
USE_LDCONFIG=	yes
USE_GL=		gl opengl
USE_KDE=	archive colorscheme config coreaddons guiaddons kirigami2 \
		ecm:build
USE_QT=		base declarative svg

.include <bsd.port.mk>
