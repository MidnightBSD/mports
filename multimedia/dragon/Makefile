PORTNAME=	dragon
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
PORTREVISION=	1
CATEGORIES=	multimedia kde kde-applications
PKGNAMESUFFIX=	-player

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KDE multimedia player with a focus on simplicity
WWW=		https://www.kde.org/applications/multimedia/dragonplayer/

LICENSE=	gpl2

LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg

USES=		cmake compiler:c++11-lang desktop-file-utils gettext gl kde:6 \
		pkgconfig qt:6 tar:xz xorg
USE_KDE=	auth codecs completion config configwidgets coreaddons crash \
		dbusaddons doctools i18n iconthemes jobwidgets kio kirigami2 \
		notifications parts phonon service solid sonnet textwidgets \
		widgetsaddons windowsystem xmlgui \
		ecm:build
USE_GL=		gl opengl
USE_QT=		base declarative multimedia
USE_XORG=	x11

CONFLICTS_INSTALL=	dragon # bin/dragon

OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
