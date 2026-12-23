PORTNAME=	kcoreaddons
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Qt addon library with a collection of non-GUI utilities
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake kde:6 kfhack qt:6 shared-mime-info tar:xz
USES+=	cpe
CPE_VENDOR=	kde
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		base declarative tools

# Requires PySide and Shiboken.
CMAKE_OFF=	BUILD_PYTHON_BINDINGS

OPTIONS_DEFINE=		INOTIFY
OPTIONS_DEFAULT=	INOTIFY

INOTIFY_DESC=		Filesystem alteration notifications using inotify
INOTIFY_LIB_DEPENDS=	libinotify.so:devel/libinotify
INOTIFY_CMAKE_BOOL_OFF=	CMAKE_DISABLE_FIND_PACKAGE_INOTIFY

.include <bsd.port.mk>
