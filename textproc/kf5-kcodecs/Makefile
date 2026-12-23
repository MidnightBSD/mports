PORTNAME=	kcodecs
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	textproc kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 library for string manipulation

LICENSE=	lgpl2.1

USES=		cmake compiler:c++11-lib gperf kde:5 kfhack qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		core linguisttools \
		buildtools:build qmake:build

.include <bsd.port.mk>
