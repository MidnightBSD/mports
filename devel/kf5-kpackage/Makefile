PORTNAME=	kpackage
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 library to load and install packages

LICENSE=	lgpl2.1+

USES=		cmake compiler:c++11-lib gettext kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	archive coreaddons i18n \
		doctools:build ecm:build
USE_QT=		core dbus \
		buildtools:build qmake:build

.include <bsd.port.mk>
