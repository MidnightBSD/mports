PORTNAME=	donnatella
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.0
CATEGORIES=	www

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Web browser with its own rendering engine written in Rust
WWW=		https://github.com/MidnightBSD/donnatella

LICENSE=	bsd2

LIB_DEPENDS=	libfontconfig.so:x11-fonts/fontconfig \
		libgraphene-1.0.so:graphics/graphene

USES=		cargo gnome pkgconfig sqlite
USE_GITHUB=	yes
GH_ACCOUNT=	MidnightBSD
USE_GNOME=	cairo gdkpixbuf glib20 gtk40 pango

CARGO_INSTALL=	no

DESKTOP_ENTRIES="Donnatella" "Web Browser" "web-browser" \
		"donnatella-browser" "Network;WebBrowser;GTK;" true

PLIST_FILES=	bin/donnatella-browser \
		bin/donnatella-dump
PORTDOCS=	COMPLIANCE.md README.md

OPTIONS_DEFINE=		DOCS MEDIA
OPTIONS_SUB=		yes

MEDIA_DESC=		Audio and video playback through GStreamer
MEDIA_USES=		gstreamer
MEDIA_USE=		GSTREAMER=good,libav
MEDIA_VARS=		CARGO_FEATURES+=donnatella-browser/media

do-install:
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/release/donnatella-browser \
		${CARGO_TARGET_DIR}/release/donnatella-dump \
		${PREFIX}/bin/

do-install-DOCS-on:
	@${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${FAKE_DESTDIR}${DOCSDIR}/

.include <bsd.port.mk>
