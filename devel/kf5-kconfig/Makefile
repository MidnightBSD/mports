PORTNAME=	kconfig
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 widgets for configuration dialogs

LICENSE=	lgpl2.1+

USES=		cmake compiler:c++11-lib cpe kde:5 kfhack qt:5 tar:xz
CPE_VENDOR=	kde
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		core dbus declarative gui linguisttools network xml \
		buildtools:build qmake:build testlib:build

.include <bsd.port.mk>
