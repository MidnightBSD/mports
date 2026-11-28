PORTNAME=	mterm
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.3
CATEGORIES=	x11

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Midnight Terminal, a GTK4 terminal emulator
WWW=		https://github.com/MidnightBSD/mterm

LICENSE=	bsd2
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libgraphene-1.0.so:graphics/graphene

USES=		cargo desktop-file-utils gnome pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	MidnightBSD
USE_GNOME=	cairo glib20 gtk40 pango
INSTALLS_ICONS=	yes

PLIST_FILES=	bin/mterm \
		share/applications/org.midnightbsd.mterm.desktop \
		share/icons/hicolor/256x256/apps/org.midnightbsd.mterm.png

post-install:
	${INSTALL_DATA} ${WRKSRC}/data/org.midnightbsd.mterm.desktop \
		${PREFIX}/share/applications/
	@${MKDIR} ${PREFIX}/share/icons/hicolor/256x256/apps
	${INSTALL_DATA} ${WRKSRC}/data/icons/hicolor/256x256/apps/org.midnightbsd.mterm.png \
		${PREFIX}/share/icons/hicolor/256x256/apps/

.include <bsd.port.mk>
