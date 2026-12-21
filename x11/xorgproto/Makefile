PORTNAME=	xorgproto
DISTVERSION=	2026.1
CATEGORIES=	x11

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	X Window System unified protocol definitions
WWW=		https://gitlab.freedesktop.org/xorg/proto/xorgproto

LICENSE=	mit XORG_X11 XORG_HPND XORG_HPND_SELL XORG_SGI_B_2 XORG_HP
LICENSE_COMB=	multi
LICENSE_NAME_XORG_X11=	X11 License
LICENSE_NAME_XORG_HPND=	Historical Permission Notice and Disclaimer
LICENSE_NAME_XORG_HPND_SELL=	Historical Permission Notice and Disclaimer, sell variant
LICENSE_NAME_XORG_SGI_B_2=	SGI Free Software License B 2.0
LICENSE_NAME_XORG_HP=	Hewlett-Packard historical license
LICENSE_FILE_mit=	${WRKSRC}/COPYING-compositeproto
LICENSE_FILE_XORG_X11=	${WRKSRC}/COPYING-x11proto
LICENSE_FILE_XORG_HPND=	${WRKSRC}/COPYING-kbproto
LICENSE_FILE_XORG_HPND_SELL=	${WRKSRC}/COPYING-damageproto
LICENSE_FILE_XORG_SGI_B_2=	${WRKSRC}/COPYING-glproto
LICENSE_FILE_XORG_HP=	${WRKSRC}/include/X11/ap_keysym.h
.for _lic in XORG_X11 XORG_HPND XORG_HPND_SELL XORG_SGI_B_2 XORG_HP
LICENSE_PERMS_${_lic}=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
.endfor

USES=		tar:xz xorg-cat:proto

CONFIGURE_ARGS=	--without-fop \
		--without-xmlto \
		--without-xsltproc \
		--disable-specs

OPTIONS_DEFINE=	DOCS

pre-patch:
	@${MKDIR} ${WRKSRC}/man

.include <bsd.port.mk>
