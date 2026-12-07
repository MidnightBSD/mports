PORTNAME=	nethack
PORTVERSION=	3.4.3
PORTREVISION=	9
CATEGORIES=	japanese games
MASTER_SITES=	SF
DISTNAME=	${PORTNAME}-${PORTVERSION:S/.//g}-src

PATCH_SITES=	OSDN/jnethack
PATCHFILES=	jnethack-${PORTVERSION}-0.11.diff.gz
PATCH_DIST_STRIP=	-p1

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Japanized NetHack
WWW=		https://sourceforge.jp/projects/jnethack/

LICENSE=	nethack
LICENSE_NAME=	NETHACK GENERAL PUBLIC LICENSE
LICENSE_FILE=	${WRKSRC}/dat/license
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

WRKSRC=		${WRKDIR}/${PORTNAME}-${PORTVERSION}

USES=		cpe gmake ncurses tar:tgz
MAKE_ENV=	GRAPHICS="${GRAPHICS}"
PLIST_SUB=	DATADIR="${HACKDIR}" \
		HACKNAME="${HACKNAME}"

MAKE_JOBS_UNSAFE=	yes

# Configure these variables as you want them to be.
HACKNAME?=	jnethack
HACKDIR?=	share/${HACKNAME}

DATADIR=	${PREFIX}/${HACKDIR}
DOCSDIR=	${PREFIX}/share/doc/${HACKNAME}
SUB_FILES=	pkg-deinstall
SUB_LIST=	HACKDIR=${HACKDIR}

OPTIONS_DEFINE=	DOCS SHELL X11
OPTIONS_DEFAULT=SHELL X11

SHELL_DESC=	Shell support

X11_USES=	xorg
X11_USE=	XORG=ice,sm,x11,xaw,xext,xmu,xpm,xt
X11_VARS=	GRAPHICS=X11_GRAPHICS

.include <bsd.mport.options.mk>

CFLAGS+=	-Wno-error=incompatible-function-pointer-types

post-patch:
	@${REINPLACE_CMD} -e 's|%%HACKNAME%%|${HACKNAME}|g' \
		-e 's|%%HACKDIR%%|${PREFIX}/${HACKDIR}|g' \
		${WRKSRC}/include/config.h \
		${WRKSRC}/sys/unix/Makefile.top \
		${WRKSRC}/sys/unix/Makefile.doc
	@${REINPLACE_CMD} -e 's|<malloc.h>|<stdlib.h>|g' \
		${WRKSRC}/win/Qt/qt_win.cpp

post-patch-SHELL-off:
	@${REINPLACE_CMD} -e 's|#define SHELL|/* #define SHELL|' \
		${WRKSRC}/include/unixconf.h

post-patch-X11-off:
	@${REINPLACE_CMD} -e 's|# define XI18N|/* # define XI18N|' \
		${WRKSRC}/include/config.h

do-configure:
	(cd ${WRKSRC}/sys/unix && ${SH} setup.sh)

post-install:
	(cd ${WRKSRC}/doc && \
		${SETENV} ${MAKE_ENV} ${MAKE} ${MAKE_ARGS} manpages)
	${INSTALL_DATA} ${WRKSRC}/win/X11/JNetHack.ad \
		${PREFIX}/lib/X11/app-defaults/JNetHack
# sys/unix/Makefile.top generates the launcher by substituting GAMEDIR, which
# is ${PREFIX}/share/${HACKNAME}.  PREFIX is stage-prefixed during install, so
# the script ends up with HACKDIR pointing into the stage directory.  Strip it
# back to the runtime path.
	@${REINPLACE_CMD} -e 's|${FAKE_DESTDIR}||g' ${PREFIX}/bin/${HACKNAME}
	@${RM} ${PREFIX}/bin/${HACKNAME}.bak

post-install-DOCS-on:
	@${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}
	(cd ${WRKSRC} && ${INSTALL_DATA} README.j ChangeLog.j INSTALL.j \
		doc/Guidebook.txt doc/jGuidebook.txt ${FAKE_DESTDIR}${DOCSDIR})

.include <bsd.port.mk>
