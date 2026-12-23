PORTNAME=	kitemmodels
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	devel kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 models for Qt Model/View system

LICENSE=	lgpl2.1+

USES=		cmake compiler:c++11-lib kde:5 qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	ecm:build
USE_QT=		core declarative network \
		buildtools:build qmake:build testlib:build

.include <bsd.port.mk>
