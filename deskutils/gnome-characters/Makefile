PORTNAME=	gnome-characters
PORTVERSION=	51.0
PORTREVISION=	1
CATEGORIES=	deskutils gnome
MASTER_SITES=	GNOME
DIST_SUBDIR=	gnome

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Find and insert unusual characters for GNOME
WWW=		https://apps.gnome.org/Characters/

LICENSE=	bsd3
LICENSE_FILE=	${WRKSRC}/COPYING

PORTSCOUT=	limit:^51\.

BUILD_DEPENDS=	update-desktop-database:devel/desktop-file-utils
LIB_DEPENDS=	libadwaita-1.so:x11-toolkits/libadwaita \
		libdbus-1.so:devel/dbus \
		libgjs.so:lang/gjs \

USES=		display:test gettext gnome iconv:wchar_t meson pkgconfig \
		python:build tar:xz
USE_LDCONFIG=	yes
USE_GNOME=	gtk40 introspection pango gnomedesktop3
INSTALLS_ICONS=	yes
BINARY_ALIAS=	python3=${PYTHON_VERSION}

GLIB_SCHEMAS=	org.gnome.Characters.gschema.xml

.if !defined(DISPLAY)
TEST_ENV+=	DISPLAY=:${XVFBPORT}
.endif

.include <bsd.port.mk>
