PORTNAME=	bh
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.2
CATEGORIES=	emulators

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Graphical GTK4 virtual machine manager for bhyve
WWW=		https://github.com/MidnightBSD/bh

LICENSE=	bsd2
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	bhyve only runs on amd64

RUN_DEPENDS=	${LOCALBASE}/share/uefi-firmware/BHYVE_UEFI_CODE.fd:sysutils/edk2@bhyve

USES=		cargo desktop-file-utils gnome pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	MidnightBSD
USE_GNOME=	cairo glib20 gtk40
INSTALLS_ICONS=	yes

ICON_SIZES=	48x48 64x64 128x128 256x256 512x512

PLIST_FILES=	bin/bh \
		share/applications/org.midnightbsd.bh.desktop \
		${ICON_SIZES:S|^|share/icons/hicolor/|:S|$|/apps/org.midnightbsd.bh.png|}

post-install:
	${INSTALL_DATA} ${WRKSRC}/data/org.midnightbsd.bh.desktop \
		${PREFIX}/share/applications/
.for s in ${ICON_SIZES}
	@${MKDIR} ${PREFIX}/share/icons/hicolor/${s}/apps
	${INSTALL_DATA} ${WRKSRC}/data/icons/hicolor/${s}/apps/org.midnightbsd.bh.png \
		${PREFIX}/share/icons/hicolor/${s}/apps/
.endfor

.include <bsd.port.mk>
