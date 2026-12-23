PORTNAME=	kpackage
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Installation and loading of additional content as packages
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gettext kde:6 kfhack qt:6 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	archive coreaddons i18n \
		ecm:build
USE_QT=		base

.include <bsd.port.mk>
