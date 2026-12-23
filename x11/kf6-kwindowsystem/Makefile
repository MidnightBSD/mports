PORTNAME=	kwindowsystem
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11 kde kde-frameworks

COMMENT=	Access to the windowing system
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

BUILD_DEPENDS=	wayland-protocols>0:graphics/wayland-protocols
LIB_DEPENDS=	libwayland-client.so:graphics/wayland \
		libxcb-keysyms.so:x11/xcb-util-keysyms \
		libxkbcommon.so:x11/libxkbcommon

USES=		cmake gl kde:6 pkgconfig kfhack qt:6 tar:xz xorg
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	ecm:build \
		plasma-wayland-protocols:build
USE_QT=		base declarative tools wayland
USE_XORG=	ice sm x11 xcb xext xfixes

.include <bsd.port.mk>
