PORTNAME=	karchive
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	archivers kde kde-frameworks

COMMENT=	Reading, creating, and manipulating file archives
MAINTAINER=	ports@MidnightBSD.org

LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cmake kde:6 kfhack pkgconfig qt:6 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		base tools

.include <bsd.port.mk>
