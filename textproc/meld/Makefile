PORTNAME=	meld
DISTVERSION=	3.22.3
CATEGORIES=	textproc devel python
MASTER_SITES=	GNOME

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	GNOME visual diff and merge tool

PORTSCOUT=	limitw:1,even
WWW=		https://meld.app/

LICENSE=	gpl2+
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	itstool:textproc/itstool
RUN_DEPENDS=	gsettings-desktop-schemas>=0:devel/gsettings-desktop-schemas

USES=		desktop-file-utils gnome meson pkgconfig python shared-mime-info \
		shebangfix tar:xz
SHEBANG_FILES=	bin/meld
USE_GNOME=	gtksourceview4 intltool libxml2:build pygobject3
OPTIONS_DEFINE=	NLS
OPTIONS_SUB=	yes

NLS_USES=		gettext

MESON_ARGS=	-Dbyte-compile=false
BINARY_ALIAS=	python3=${PYTHON_CMD}
GLIB_SCHEMAS=	org.gnome.meld.gschema.xml
INSTALLS_ICONS=	yes
NO_ARCH=	yes

post-patch:
	@${REINPLACE_CMD} -e "s|dependency('python3'|dependency('python-${PYTHON_VER}'|" \
		${WRKSRC}/meson.build

post-install-NLS-off:
	@${RM} -r ${FAKE_DESTDIR}${PREFIX}/share/locale

.include <bsd.port.mk>
