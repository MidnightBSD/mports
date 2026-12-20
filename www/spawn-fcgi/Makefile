PORTNAME=	spawn-fcgi
PORTVERSION=	1.6.6
CATEGORIES=	www
MASTER_SITES=	https://download.lighttpd.net/spawn-fcgi/releases-1.6.x/

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Spawns fastcgi applications
WWW=		https://redmine.lighttpd.net/projects/spawn-fcgi

LICENSE=	bsd3
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cpe meson
USE_RC_SUBR=	spawn-fcgi
CPE_VENDOR=	lighttpd

PLIST_FILES=	bin/spawn-fcgi \
		share/man/man1/spawn-fcgi.1.gz

.include <bsd.port.pre.mk>

SUB_LIST+=	REQUIRE="LOGIN cleanvar"

.include <bsd.port.post.mk>
