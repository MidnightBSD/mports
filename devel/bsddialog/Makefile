PORTNAME=	bsddialog
DISTVERSION=	1.0.1
PORTREVISION=	1
CATEGORIES=	devel

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Text User Interface Widgets
WWW=		https://gitlab.com/alfix/bsddialog

LICENSE=	bsd2
LICENSE_FILE=	${WRKSRC}/LICENSE

USE_LDCONFIG=	yes
USE_GITLAB=	yes
GL_ACCOUNT=	alfix

LIBDIR=		${WRKSRC}/lib
HEADERS=	${LIBDIR}/bsddialog.h ${LIBDIR}/bsddialog_progressview.h \
		${LIBDIR}/bsddialog_theme.h
UTILDIR=	${WRKSRC}/utility

MAKE_ARGS=	-DNORPATH

do-install:
	${INSTALL_DATA} ${HEADERS} ${PREFIX}/include
	${INSTALL_LIB} ${LIBDIR}/lib${PORTNAME}.so.${PORTVERSION} ${PREFIX}/lib/
	${INSTALL} -l rs ${PREFIX}/lib/lib${PORTNAME}.so.${PORTVERSION} ${PREFIX}/lib/lib${PORTNAME}.so
	${INSTALL_DATA} ${LIBDIR}/lib${PORTNAME}.a /${PREFIX}/lib
	${INSTALL_MAN} ${LIBDIR}/${PORTNAME}.3 ${PREFIX}/share/man/man3/
	${INSTALL_PROGRAM} ${UTILDIR}/${PORTNAME} ${PREFIX}/bin
	${INSTALL_MAN} ${UTILDIR}/${PORTNAME}.1 ${PREFIX}/share/man/man1/

.include <bsd.port.mk>
