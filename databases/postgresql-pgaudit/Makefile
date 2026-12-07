PORTNAME=		pgaudit
#DISTVERSIONPREFIX=	v
PORTVERSION=	18.0
CATEGORIES=		databases
PKGNAMEPREFIX=	postgresql${PGSQL_VER:S|.||}-

MAINTAINER=		ports@MidnightBSD.org
COMMENT=		PostgreSQL Audit Extension
WWW=			https://www.pgaudit.org/

LICENSE=		pgsql

USES=			gmake pgsql:18
# bsd.mport.mk loads pgsql.mk for WANT_PGSQL before USES arguments are
# parsed, so the version in USES is otherwise ignored
pgsql_ARGS=		18
WANT_PGSQL=		server
USE_GITHUB=		yes
GH_ACCOUNT=		pgaudit

MAKE_ENV=		USE_PGXS=1

PLIST_FILES=	lib/postgresql/pgaudit.so \
		share/postgresql/extension/pgaudit--18.0.sql \
		share/postgresql/extension/pgaudit.control

post-install:
	${STRIP_CMD} ${PREFIX}/lib/postgresql/pgaudit.so

.include <bsd.port.mk>
