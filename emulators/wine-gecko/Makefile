PORTNAME=	wine-gecko
DISTVERSION=	2.47.4
PORTREVISION=	1
CATEGORIES=	emulators
MASTER_SITES=	https://dl.winehq.org/wine/wine-gecko/${DISTVERSION}/
EXTRACT_SUFX=	.msi
EXTRACT_ONLY=

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Gecko Layout Engine for Wine (HTML support)

PORTSCOUT=	ignore:1
WWW=		https://wiki.winehq.org/Gecko

LICENSE=	MPL20 gpl2 gpl3 lgpl2.1 lgpl3
LICENSE_COMB=	multi

ONLY_FOR_ARCHS=	amd64 i386

NO_BUILD=	yes
PLIST_SUB+=	GECKO_VERSION="${DISTVERSION}"
DATADIR=	${PREFIX}/share/wine

.include <bsd.port.pre.mk>

# 32-bit programs need the x86 msi.  On amd64, wine (emulators/wine-proton
# with new WoW64) runs them in the same prefix, so ship both there.
GECKO_ARCHS=	x86
.if ${ARCH} == amd64
GECKO_ARCHS+=	x86_64
.endif

DISTFILES=	${GECKO_ARCHS:S|^|${PORTNAME}-${DISTVERSION}-|:S|$|${EXTRACT_SUFX}|}
PLIST_FILES=	${GECKO_ARCHS:S|^|share/wine/gecko/${PORTNAME}-${DISTVERSION}-|:S|$|.msi|}
PLIST_DIRSTRY=	share/wine/gecko share/wine

do-install:
	@${MKDIR} ${DATADIR}/gecko
.for a in ${GECKO_ARCHS}
	${INSTALL_DATA} ${DISTDIR}/${PORTNAME}-${DISTVERSION}-${a}.msi ${DATADIR}/gecko
.endfor

.include <bsd.port.post.mk>
