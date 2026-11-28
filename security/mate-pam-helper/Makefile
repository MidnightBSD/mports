PORTNAME=	mate-pam-helper
DISTVERSION=	1.3
CATEGORIES=	security sysutils

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	MATE authenticate applications requiring PAM services
WWW=		https://github.com/ghostbsd/mate-pam-helper

LICENSE=	bsd2

USES=		uidfix
FAKE_OPTS=	trueprefix
USE_CSTD=	c11
USE_GITHUB=	yes
GH_ACCOUNT=	GhostBSD

PLIST_FILES=	bin/mate_pam_helper

.include <bsd.mport.options.mk>

.if ${OPSYS} == FreeBSD || ${OPSYS} == MidnightBSD
CFLAGS+=	-Wno-error=unused-but-set-variable
.endif

.include <bsd.port.mk>
