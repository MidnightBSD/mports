PORTNAME=	kcontacts
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	net kde kde-frameworks

COMMENT=	Support for vCard contacts
MAINTAINER=	ports@MidnightBSD.org

LICENSE=	lgpl

USES=		cmake gettext gl kde:6 qt:6 tar:xz
USE_LDCONFIG=	yes
USE_GL=		gl opengl
USE_KDE=	codecs config coreaddons i18n \
		ecm:build
USE_QT=		base declarative

.include <bsd.port.mk>
