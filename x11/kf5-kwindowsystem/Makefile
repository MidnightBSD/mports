PORTNAME=	kwindowsystem
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11 kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 library for access to the windowing system

LICENSE=	lgpl

LIB_DEPENDS=	libxcb-keysyms.so:x11/xcb-util-keysyms

USES=		cmake compiler:c++11-lib kde:5 kfhack pkgconfig qt:5 tar:xz xorg
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		core gui linguisttools widgets x11extras \
		buildtools:build qmake:build testlib:build
USE_XORG=	ice sm x11 xcb xext xfixes xrender

.include <bsd.port.mk>
