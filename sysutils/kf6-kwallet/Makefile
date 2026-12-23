PORTNAME=	kwallet
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	sysutils kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Safe desktop-wide storage for passwords

LICENSE=	lgpl

LIB_DEPENDS=	libassuan.so:security/libassuan \
		libgcrypt.so:security/libgcrypt \
		libsecret-1.so:security/libsecret \
		libgpgme.so:security/gpgme \
		libgpgmepp.so:security/gpgmepp \
		libqca-qt6.so:devel/qca@qt6

USES=		cmake desktop-file-utils gettext-tools gl kde:6 kfhack pkgconfig qt:6 tar:xz xorg
USE_GL=		gl opengl
USE_LDCONFIG=	yes
USE_KDE=	colorscheme config coreaddons crash dbusaddons i18n \
		notifications widgetsaddons windowsystem \
		ecm:build doctools:build
USE_QT=		base
USE_XORG=	x11

.include <bsd.port.mk>
