PORTNAME=	midnight-text-editor
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.0
CATEGORIES=	editors

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Native GTK 4 text editor written in Rust
WWW=		https://github.com/MidnightBSD/midnight-text-editor

LICENSE=	bsd2
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libgraphene-1.0.so:graphics/graphene

USES=		cargo desktop-file-utils gnome pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	MidnightBSD
USE_GNOME=	cairo gdkpixbuf glib20 gtk40 gtksourceview5 pango

PLIST_FILES=	bin/midnight-text-editor \
		share/applications/org.midnight.TextEditor.desktop \
		share/icons/hicolor/scalable/apps/org.midnight.TextEditor.svg

post-install:
	${MKDIR} ${PREFIX}/share/applications \
		${PREFIX}/share/icons/hicolor/scalable/apps
	${INSTALL_DATA} ${WRKSRC}/data/org.midnight.TextEditor.desktop \
		${PREFIX}/share/applications/
	${INSTALL_DATA} ${WRKSRC}/data/icons/hicolor/scalable/apps/org.midnight.TextEditor.svg \
		${PREFIX}/share/icons/hicolor/scalable/apps/

.include <bsd.port.mk>
