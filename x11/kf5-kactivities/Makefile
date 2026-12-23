PORTNAME=	kactivities
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11 kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 runtime and library to organize work in separate activities

LICENSE=	lgpl

BUILD_DEPENDS=	boost-libs>1.53:devel/boost-libs

USES=		cmake compiler:c++11-lib gettext kde:5 kfhack pathfix qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	config coreaddons service windowsystem \
		ecm:build
USE_QT=		core dbus declarative gui network sql \
		buildtools:build qmake:build

.include <bsd.port.mk>
