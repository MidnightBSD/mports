PORTNAME=	kdbusaddons
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Convenience classes for D-Bus
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

LIB_DEPENDS=	libxkbcommon.so:x11/libxkbcommon

USES=		cmake gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		base tools

.include <bsd.port.mk>
