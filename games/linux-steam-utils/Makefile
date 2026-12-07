PORTNAME=	steam-utils
DISTVERSION=	20260923
PORTREVISION=	1
CATEGORIES=	games linux
PKGNAMEPREFIX=	linux-

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Steam launcher for MidnightBSD
WWW=		https://github.com/shkhln/linuxulator-steam-utils

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64

RUN_DEPENDS=	ca_root_nss>=0:security/ca_root_nss \
		gtar:archivers/gtar \
		liberation-fonts-ttf>=0:x11-fonts/liberation-fonts-ttf \
		zenity:x11/zenity

USES=		linux:rl9 ruby:run

USE_GITHUB=	yes
GH_ACCOUNT=	shkhln
GH_PROJECT=	linuxulator-steam-utils
GH_TAGNAME=	9cfe804

USE_LINUX=	alsa-plugins-oss dbuslibs devtools:build dri gtk2 nss

# The upstream install target ignores DESTDIR.
EXTRA_FAKE_MAKEARGS=	PREFIX=${FAKE_DESTDIR}${TRUE_PREFIX}
ALL_TARGET=	build

SUB_FILES=	pkg-message steam-launcher steam.desktop

.include <bsd.mport.options.mk>

post-install:
	${LN} -s ../steam-utils/bin/steam         ${PREFIX}/bin/steam
	${LN} -s ../steam-utils/bin/lsu-bootstrap ${PREFIX}/bin/steam-install # deprecated since 2024-03-23
	${LN} -s ../steam-utils/bin/lsu-wine-env  ${PREFIX}/bin/lsu-wine-env
	${STRIP_CMD} ${PREFIX}/steam-utils/bin/lsu-freebsd-to-linux-env
	${INSTALL_SCRIPT} ${WRKDIR}/steam-launcher ${PREFIX}/bin
	@${MKDIR} ${DESKTOPDIR}
	${INSTALL_DATA} ${WRKDIR}/steam.desktop ${DESKTOPDIR}

.include <bsd.port.mk>
