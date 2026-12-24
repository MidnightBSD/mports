PORTNAME=	mimetreeparser
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
PORTREVISION=	1
CATEGORIES=	net kde kde-applications

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Parser for MIME trees 
WWW=		https://www.kde.org/

LICENSE=	lgpl2.1

USES=		cmake compiler:c++11-lib gettext kde:6 qt:6 tar:xz
USE_LDCONFIG=	yes
USE_KDE=	calendarcore libkleo mbox mime \
		ecm:build
USE_QT=		base

DESCR=		${.CURDIR:H:H}/deskutils/kdepim/pkg-descr

OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
