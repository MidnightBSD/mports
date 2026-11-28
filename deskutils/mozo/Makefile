PORTNAME=	mozo
DISTVERSION=	1.28.0
CATEGORIES=	deskutils mate
MASTER_SITES=	https://github.com/mate-desktop/${PORTNAME}/releases/download/v${DISTVERSION}/
DIST_SUBDIR=	mate

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Editor for the freedesktop.org menu specification
WWW=		https://mate-desktop.org/

LICENSE=	lgpl20+
LICENSE_GROUPS=	FSF GPL OSI
LICENSE_NAME=	GNU Lesser General Public License version 2.0 (or later)
LICENSE_FILE=	${WRKSRC}/COPYING
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

RUN_DEPENDS=	${LOCALBASE}/bin/mate-desktop-item-edit:x11/mate-panel

USES=		gettext-tools gmake gnome localbase mate pkgconfig \
		python tar:xz
USE_GNOME=	gtk30 intltool pygobject3
USE_MATE=	menus
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
NO_ARCH=	yes

PORTSCOUT=	site:https://github.com/mate-desktop/mozo/releases/ limitw:1,even

NLS_USES=	gettext
OPTIONS_DEFINE=	NLS
OPTIONS_SUB=	yes

NLS_CONFIGURE_ENABLE=	nls

.include <bsd.port.mk>
