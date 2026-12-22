PORTNAME=	cinnamon-screensaver
PORTVERSION=	6.4.1
CATEGORIES=	x11 gnome
DIST_SUBDIR=	gnome

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Cinnamon screen saver and locker
WWW=		https://github.com/linuxmint/cinnamon-screensaver

LICENSE=	gpl2 lgpl2.1
LICENSE_COMB=	multi
LICENSE_FILE_gpl2 =	${WRKSRC}/COPYING
LICENSE_FILE_lgpl2.1=	${WRKSRC}/COPYING.LIB

BUILD_DEPENDS=	gsettings-desktop-schemas>=3.2.0:devel/gsettings-desktop-schemas
LIB_DEPENDS=	libaccountsservice.so:sysutils/accountsservice \
		libcinnamon-desktop.so:x11/cinnamon-desktop \
		libdbus-glib-1.so:devel/dbus-glib \
		libxdo.so:x11/xdotool
RUN_DEPENDS=	${LOCALBASE}/lib/pam_gnome_keyring.so:security/gnome-keyring \
		${PYTHON_PKGNAMEPREFIX}cairo>0:graphics/py-cairo@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setproctitle>0:devel/py-setproctitle@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-xapp>0:x11/py-python-xapp@${PY_FLAVOR} \
		${LOCALBASE}/libexec/unix-selfauth-helper:security/unix-selfauth-helper

USES=		gnome localbase:ldflags meson pkgconfig python shebangfix xorg
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	linuxmint

USE_XORG=	x11 xext xrandr

USE_GNOME=	cairo gdkpixbuf glib20 gtk-update-icon-cache gtk30 introspection:build pygobject3

SHEBANG_GLOB=	*.py
BINARY_ALIAS=	python3=${PYTHON_CMD}

INSTALLS_ICONS=	yes

SUB_FILES+=	cinnamon-screensaver.pam

OPTIONS_DEFINE=		LOCKING SETRES XINERAMA
OPTIONS_DEFAULT=	LOCKING XINERAMA

LOCKING_DESC=	Compile in support for locking the display
SETRES_DESC=	Use setresuid/setresgid in the setuid.c helper

LOCKING_MESON_TRUE=	locking
SETRES_MESON_TRUE=	setres
XINERAMA_USE=		xorg=xinerama
XINERAMA_MESON_TRUE=	xinerama

post-patch:
	@${REINPLACE_CMD} -e 's|/usr/share|${PREFIX}/share|' \
		${WRKSRC}/src/pamhelper/cinnamon-screensaver-pam-helper.c \
		${WRKSRC}/libcscreensaver/test-passwd.c \
		${WRKSRC}/src/cinnamon-screensaver-command.py \
		${WRKSRC}/src/cinnamon-screensaver-main.py \
		${WRKSRC}/src/passwordEntry.py
	@${REINPLACE_CMD} -e 's|/etc/pam|${PREFIX}/etc/pam|g' \
		${WRKSRC}/libcscreensaver/cs-auth-pam.c

post-install:
	${INSTALL_DATA} ${WRKDIR}/cinnamon-screensaver.pam \
		${PREFIX}/etc/pam.d/cinnamon-screensaver

.include <bsd.port.mk>
