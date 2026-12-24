PORTNAME=	kpeople
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Provides access to all contacts and aggregates them by person
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gettext gl kde:6 kfhack qt:6 tar:xz
USE_LDCONFIG=	yes
USE_GL=		gl opengl
USE_KDE=	coreaddons i18n itemviews widgetsaddons contacts \
		ecm:build
USE_QT=		base declarative

.include <bsd.port.mk>
