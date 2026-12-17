PORTNAME=	bh
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.1
CATEGORIES=	emulators

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Graphical GTK4 virtual machine manager for bhyve
WWW=		https://github.com/MidnightBSD/bh

LICENSE=	bsd2
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	bhyve only runs on amd64

RUN_DEPENDS=	${LOCALBASE}/share/uefi-firmware/BHYVE_UEFI_CODE.fd:sysutils/edk2@bhyve

USES=		cargo gnome pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	MidnightBSD
USE_GNOME=	cairo glib20 gtk40

PLIST_FILES=	bin/bh

.include <bsd.port.mk>
