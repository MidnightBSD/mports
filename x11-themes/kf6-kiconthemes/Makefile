PORTNAME=	kiconthemes
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11-themes kde kde-frameworks

COMMENT=	Icon GUI utilities
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

LIB_DEPENDS=	libxkbcommon.so:x11/libxkbcommon

USES=		cmake gettext gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	archive breeze-icons colorscheme config configwidgets i18n widgetsaddons \
		ecm:build
USE_QT=		base declarative svg

.include <bsd.port.mk>
