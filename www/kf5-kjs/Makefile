PORTNAME=	kjs
DISTVERSION=	${KDE_FRAMEWORKS_VERSION}
PORTREVISION=	1
CATEGORIES=	www kde kde-frameworks

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	KF5 library providing an ECMAScript interpreter

LICENSE=	lgpl

LIB_DEPENDS=	libpcre.so:devel/pcre

USES=		cmake compiler:c++11-lib kde:5 kfhack perl5 pkgconfig qt:5 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	doctools:build ecm:build
USE_PERL5=	build
USE_QT=		core \
		buildtools:build qmake:build

.include <bsd.port.mk>
