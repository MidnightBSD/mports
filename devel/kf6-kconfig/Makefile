PORTNAME=	kconfig
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Persistent platform-independent application settings.
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gl kde:6 kfhack qt:6 tar:xz
USES+=	cpe
CPE_VENDOR=	kde
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		base declarative tools

.include <bsd.port.mk>
