PORTNAME=	gspiceui
PORTVERSION=	1.1.00
PORTREVISION=	8
CATEGORIES=	cad
MASTER_SITES=	SF/${PORTNAME}/gSpiceUI/${PORTNAME}-v${PORTVERSION}
DISTNAME=	${PORTNAME}-v${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	GUI for ngspice and gnucap circuit simulators
WWW=		http://users.tpg.com.au/micksw012/gspiceui.html

LICENSE=	gpl3

OPTIONS_DEFINE=	DOCS EXAMPLES

USE_WX=		3.0
USES=		compiler:c++11-lib gmake pkgconfig

CXXFLAGS+=	-std=c++11

DESKTOP_ENTRIES=	"GSpiceUI" "Circuit Simulator GUI" \
			"${PREFIX}/share/pixmaps/gspiceui-48x48.xpm" \
			"gspiceui" "Science;Electronics;" false

PORTDOCS=	*
PORTEXAMPLES=	*
PLIST_FILES=	bin/gspiceui share/pixmaps/gspiceui-48x48.xpm \
		share/man/man1/gspiceui.1.gz

.include <bsd.port.pre.mk>

.if ${CHOSEN_COMPILER_TYPE} == gcc
CFLAGS:=	${CFLAGS:C/-O[2-9]/-O1/g}
.endif

post-patch:
	@${REINPLACE_CMD} -e 's|share/gspiceui|${DOCSDIR}|g' \
	    ${WRKSRC}/src/main/HelpTasks.cpp

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/bin/gspiceui ${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/src/icons/gspiceui-48x48.xpm \
	    ${PREFIX}/share/pixmaps
	${INSTALL_MAN} ${WRKSRC}/gspiceui.1 ${PREFIX}/share/man/man1
	@${MKDIR} ${DOCSDIR}
	@(cd ${WRKSRC} && ${COPYTREE_SHARE} html ${DOCSDIR} \
		"! -name Makefile")
	@${MKDIR} ${EXAMPLESDIR}
.for dir in lib sch
	@(cd ${WRKSRC} && ${COPYTREE_SHARE} ${dir} ${EXAMPLESDIR} \
		"! -name Makefile")
.endfor

.include <bsd.port.post.mk>
