PORTNAME=	ktextwidgets
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	x11-toolkits kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 advanced text editing widgets

LICENSE=	lgpl

USES=		cmake compiler:c++11-lib gettext kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	auth codecs completion config configwidgets \
		coreaddons i18n service sonnet widgetsaddons \
		ecm:build
USE_QT=		core gui widgets xml \
		buildtools:build qmake:build

OPTIONS_DEFINE=		AUDIO
OPTIONS_DEFAULT=	AUDIO

AUDIO_DESC=		Audio notifications/speech support
AUDIO_USE=		QT=speech

.include <bsd.port.mk>
