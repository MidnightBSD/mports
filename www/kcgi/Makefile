PORTNAME=	kcgi
PORTVERSION=	1.0.1
PORTREVISION=	1
CATEGORIES=	www devel
MASTER_SITES=	http://kristaps.bsd.lv/kcgi/snapshots/

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Minimal sandboxed CGI library in C
WWW=		https://kristaps.bsd.lv/kcgi/

LICENSE=	iscl

USES=		compiler:c11 tar:tgz
USE_LDCONFIG=	yes

OPTIONS_DEFINE=	EXAMPLES

HAS_CONFIGURE=	yes
MAKE_ARGS=	DATADIR=${EXAMPLESDIR} INSTALL_PROGRAM="${INSTALL_PROGRAM}" \
		MANDIR=${PREFIX}/share/man
USE_RC_SUBR=	kfcgi

.include <bsd.port.mk>
