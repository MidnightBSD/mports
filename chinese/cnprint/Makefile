PORTNAME=	cnprint
PORTVERSION=	3.30b
CATEGORIES=	chinese print
MASTER_SITES=	https://people.cs.nycu.edu.tw/~lwhsu/ports/distfiles/${PORTNAME}-${PORTVERSION}/
DISTFILES=	cnprint330b.c cnprint330b.readme ttfb330b.c cnprint330b.hlp \
		cnprint33.cmd helvet.dat  mssong.ttf.gz mssong.htf \
		mshei.ttf.gz mshei.htf cc48s.hbf cc48.sym.gz cc48s.1.gz \
		cc48s.2.gz hbf.tar.gz ntu_kai48.hbf ntu_kai48.bin.gz

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Print CJK text (or convert to PostScript)
WWW=		https://www.ywpw.com/cai/software/

LICENSE=	CNPRINT
LICENSE_NAME=	CNPRINT license
LICENSE_TEXT=	Free for non-commercial and personal use only. Copyright Yidao Cai.\
		The source code may not be included in other software without\
		permission from the author. THERE IS NO WARRANTY FOR CNPRINT.\
		See the Author section of cnprint330b.hlp for details.
LICENSE_PERMS=	dist-mirror no-dist-sell pkg-mirror no-pkg-sell auto-accept

DIST_SUBDIR=	${PORTNAME}-${PORTVERSION}
FILES=		${WRKSRC}/*.sym ${WRKSRC}/*.htf ${WRKSRC}/*.hbf \
		${WRKSRC}/*.bin ${WRKSRC}/*.ttf

OPTIONS_DEFINE=	A4SIZE
OPTIONS_DEFAULT=	A4SIZE

A4SIZE_DESC=	Set A4 (not Letter) as a default paper size

do-extract:
	${MKDIR} ${WRKSRC}
.for i in ${DISTFILES}
	${CP} ${DISTDIR}/${DIST_SUBDIR}/${i} ${WRKSRC}
.endfor
	cd ${WRKSRC} ; \
	${TAR} pzvxf hbf.tar.gz ; ${MV} hbf/* . ; \
	${RM} -r hbf ; \
	${GUNZIP_CMD} *.gz || ${TRUE}

post-patch:
	@${REINPLACE_CMD} -e 's,/usr/local/src,${PREFIX}/share,' \
		${WRKSRC}/cnprint330b.c
	@${REINPLACE_CMD} -e 's/\(DEFAULT_JIS_FONT\):.*$$/\1: kanji48.hbf/; \
		s/\(DEFAULT_BIG5FONT\):.*$$/\1: ntu_kai48.hbf/; \
		s/\(DEFAULT_ENCODING\):.*$$/\1: BIG5/' ${WRKSRC}/cnprint33.cmd
post-patch-A4SIZE-on:
	@${REINPLACE_CMD} -e 's/\(DEFAULT_PAPERSIZE\):.*$$/\1: 8.27 11.69/' \
		${WRKSRC}/cnprint33.cmd

do-build:
	cd ${WRKSRC} ; \
	${CC} cnprint330b.c ttfb330b.c -o cnprint -DPREFIX=\"${PREFIX}\"

do-install:
	${MKDIR} ${DATADIR}
	${INSTALL_PROGRAM} ${WRKSRC}/cnprint ${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/${PORTNAME}33.cmd  ${DATADIR}/${PORTNAME}.cmd
	${INSTALL_DATA} ${FILES} ${DATADIR}

.include <bsd.port.mk>
