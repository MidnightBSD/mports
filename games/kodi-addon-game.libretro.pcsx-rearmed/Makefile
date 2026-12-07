PORTNAME=	game.libretro.pcsx-rearmed
PORTVERSION=	25.0.0.72.20260330
DISTVERSIONSUFFIX=	-Piers
CATEGORIES=	games

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Kodi game addon for Sony - PlayStation (PCSX ReARMed)
WWW=		https://github.com/kodi-game/game.libretro.pcsx-rearmed

LICENSE=	gpl2+

LIBRETRO_PORT=	libretro-pcsx_rearmed

RUN_DEPENDS=	kodi-addon-game.libretro>=0:games/kodi-addon-game.libretro \
		${LIBRETRO_PORT}>=0:games/${LIBRETRO_PORT}

NO_ARCH=	yes

USES=		kodi
USE_GITHUB=	yes
GH_ACCOUNT=	kodi-game
GH_TAGNAME=	af400a7e20b15d340429a6b1ef942e1cdcfb291f

do-build:
	@${MKDIR} ${WRKSRC}/lib
	@LIBRARY_FILENAME_FULL=`${MAKE} -C ../${LIBRETRO_PORT} -V PLIST_FILES | ${SED} 's| .*||g'` && \
	LIBRARY_FILENAME=`basename "$${LIBRARY_FILENAME_FULL}"` && \
	${LN} -sf "${LOCALBASE}/$${LIBRARY_FILENAME_FULL}" ${WRKSRC}/lib/ && \
	${REINPLACE_CMD} -e 's|@PLATFORM@|freebsd|g' \
		-e "s|@LIBRARY_FILENAME@|$${LIBRARY_FILENAME}|g" \
		${WRKSRC}/${PORTNAME}/addon.xml.in
	@${MV} ${WRKSRC}/${PORTNAME}/addon.xml.in ${WRKSRC}/${PORTNAME}/addon.xml
	@${RM} -f ${WRKSRC}/${PORTNAME}/addon.xml.in.bak

do-install:
	@${MKDIR} ${FAKE_DESTDIR}${PREFIX}/lib/kodi/addons/${PORTNAME} \
		${FAKE_DESTDIR}${PREFIX}/share/kodi/addons
	@(cd ${WRKSRC}/lib/ && ${COPYTREE_SHARE} * ${FAKE_DESTDIR}${PREFIX}/lib/kodi/addons/${PORTNAME})
	@(cd ${WRKSRC} && ${COPYTREE_SHARE} ${PORTNAME} ${FAKE_DESTDIR}${PREFIX}/share/kodi/addons)

.include <bsd.port.mk>
