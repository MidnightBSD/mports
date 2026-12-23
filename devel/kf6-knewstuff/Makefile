PORTNAME=	knewstuff
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

COMMENT=	Framework for downloading and sharing additional application data
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake desktop-file-utils gettext gl kde:6 kfhack qt:6 tar:xz
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	archive attica config coreaddons i18n package syndication \
		widgetsaddons \
		ecm:build \
		kirigami2:run
USE_QT=		base declarative

.include <bsd.port.mk>
