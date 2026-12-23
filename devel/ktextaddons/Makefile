PORTNAME=	ktextaddons
DISTVERSION=	1.8.0
PORTREVISION=	1
CATEGORIES=	devel kde
MASTER_SITES=	KDE/stable/${PORTNAME}/

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Various text handling addons
WWW=		https://invent.kde.org/libraries/ktextaddons/

LICENSE=	lgpl+

LIB_DEPENDS=	libqt6keychain.so:security/qtkeychain@qt6

USES=		gettext cmake kde:6 kfhack qt:6 tar:xz xorg
USE_LDCONFIG=	yes
USE_KDE=	archive coreaddons colorscheme i18n itemviews kio sonnet \
		syntaxhighlighting textwidgets widgetsaddons \
		ecm:build
USE_QT=		base multimedia speech
USE_XORG=	x11

PLIST_SUB+=	LIBVERSION=${PORTVERSION}

.include <bsd.port.mk>
