PORTNAME=	kjsembed
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	www kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 library for binding JavaScript objects to QObjects

LICENSE=	lgpl

USES=		cmake compiler:c++11-lib gettext gl kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_GL=		gl
USE_KDE=	i18n js \
		doctools:build ecm:build
USE_QT=		core gui svg uiplugin uitools widgets xml \
		buildtools:build qmake:build

.include <bsd.port.mk>
