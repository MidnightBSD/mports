PORTNAME=	c2t
PORTVERSION=	1.0
CATEGORIES=	chinese
MASTER_SITES=	ftp://ftp.cuhk.hk/pub/chinese/ifcss/software/unix/convert/:file  \
		ftp://ftp.cuhk.hk/pub/chinese/ifcss/software/x-win/cxterm/dict/gb/:dict
DISTFILES=	c2t.tar.gz:file TONEPY.tit:dict

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Translates GB/Big5 encoding to tone pinyin

LICENSE=	c2t
LICENSE_NAME=	c2t freely distributed, no license text
LICENSE_TEXT=	The upstream c2t sources and the TONEPY.tit dictionary carry no copyright or licence notice and are freely distributed from ftp.cuhk.hk.
LICENSE_PERMS=	dist-mirror pkg-mirror auto-accept

NO_WRKSUBDIR=	yes
EXTRACT_ONLY=	c2t.tar.gz

CFLAGS+=	-Dregister=

do-install:
	@${MKDIR} ${PREFIX}/bin ${PREFIX}/share/man/man1
	@${MKDIR} ${PREFIX}/share/chinese/gb
	${INSTALL_PROGRAM} ${WRKSRC}/c2t ${PREFIX}/bin
	${INSTALL_DATA} ${DISTDIR}/TONEPY.tit ${PREFIX}/share/chinese/gb
	${INSTALL_MAN} ${WRKSRC}/${PORTNAME}.1 ${PREFIX}/share/man/man1

.include <bsd.port.mk>
