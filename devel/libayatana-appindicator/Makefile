PORTNAME=	libayatana-appindicator
PORTVERSION=	0.5.94
PORTREVISION=	1
CATEGORIES=	devel

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Ayatana Application Indicators Shared Library
WWW=		https://github.com/AyatanaIndicators/libayatana-appindicator

LICENSE=	lgpl3

BUILD_DEPENDS=	lcov>=0:devel/lcov

USES=	cmake localbase:ldflags gnome pkgconfig vala:build

LIB_DEPENDS=	libharfbuzz.so:print/harfbuzz \
		libgtest.so:devel/googletest \
		libayatana-indicator3.so:devel/libayatana-indicator \
		libdbusmenu-glib.so:devel/libdbusmenu \
		libayatana-ido3-0.4.so:devel/ayatana-ido

USE_GNOME=	introspection gtk30 glib20 pango atk cairo gdkpixbuf
CMAKE_OFF=	ENABLE_BINDINGS_MONO \
		ENABLE_GTKDOC \
		FLAVOUR_GTK2

USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	AyatanaIndicators

post-install:
	${STRIP_CMD} ${PREFIX}/lib/libayatana-appindicator3.so.*

.include <bsd.port.mk>
