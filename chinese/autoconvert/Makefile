PORTNAME=	autoconvert
PORTVERSION=	0.3.16
CATEGORIES=	chinese
MASTER_SITES=	https://storage.googleapis.com/google-code-archive-downloads/v2/code.google.com/libhz/
DISTNAME=	${PKGNAMEPREFIX}${PORTNAME}-${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Intelligent Chinese encoding converter
WWW=		http://banyan.dlut.edu.cn/~ygh/

LICENSE=	gpl2 gpl3
LICENSE_COMB=	dual

MAKE_JOBS_UNSAFE=	yes
FAKE_OPTS=	trueprefix
USE_LDCONFIG=	yes
WRKSRC=		${WRKDIR}/${PORTNAME}-${PORTVERSION}

OPTIONS_DEFINE=	DOCS

post-patch:
	@${REINPLACE_CMD} -e 's|CFLAG|CFLAGS|' -e 's|make|$$(MAKE)|' \
		${WRKSRC}/Makefile
	@${REINPLACE_CMD} -e 's|gcc|${CC}|' -e 's|LIBS=|&${LDFLAGS} |' \
		-e 's|CFLAGS=|&${CPPFLAGS} ${CFLAGS} |' \
		${WRKSRC}/Makefile ${WRKSRC}/hzconvert/Makefile

post-install-DOCS-on:
	${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}/
	cd ${WRKSRC}/ && ${INSTALL_DATA} ChangeLog Readme TODO Thanks Version ${FAKE_DESTDIR}${DOCSDIR}/

.include <bsd.port.mk>
