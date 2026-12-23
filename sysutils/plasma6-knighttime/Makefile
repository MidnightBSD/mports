PORTNAME=	knighttime
DISTVERSION=	${KDE_PLASMA_VERSION}
PORTREVISION=	1
CATEGORIES=	sysutils kde kde-plasma

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Helpers for scheduling the dark-light cycle

LICENSE=	lgpl

USES=		cmake desktop-file-utils gettext kde:6 qt:6 tar:xz xorg
USE_LDCONFIG=	yes
USE_KDE=	config coreaddons dbusaddons holidays i18n \
		ecm:build
USE_QT=		base positioning
USE_XORG=	x11 xcb

.include <bsd.port.mk>
