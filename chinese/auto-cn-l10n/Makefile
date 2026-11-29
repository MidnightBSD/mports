PORTNAME=	auto-cn-l10n
PORTVERSION=	1.1
CATEGORIES=	chinese
#MASTER_SITES=	ftp://local-distfiles.freebsd.org.cn/pub/china-ports/hamigua/
MASTER_SITES=	LOCAL/delphij
DISTNAME=	zh-${PORTNAME}-${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Automatic localization for Simplified Chinese zh_CN.eucCN locale

LICENSE=	AUTOCNL10N
LICENSE_NAME=	auto-cn-l10n (no license stated by the author)
LICENSE_TEXT=	The distribution ships no license or redistribution terms for these\
		configuration templates.
LICENSE_PERMS=	dist-mirror pkg-mirror auto-accept

NO_BUILD=	yes
SUB_FILES=	pkg-message

OPTIONS_DEFINE=		WQY FIREFLYTTF FCITX SCIM
OPTIONS_DEFAULT=	WQY SCIM
WQY_DESC=		WenQuanYi Bitmap Song Font
FIREFLYTTF_DESC=	Firefly TrueType Font
FCITX_DESC=		GBK Chinese XIM server
SCIM_DESC=		Smart Common Input Method platform

WQY_RUN_DEPENDS=	${LOCALBASE}/share/fonts/wqy/wenquanyi_10pt.pcf:x11-fonts/wqy
FIREFLYTTF_RUN_DEPENDS=	${LOCALBASE}/share/fonts/TrueType/fireflysung.ttf:chinese/fireflyttf
FCITX_RUN_DEPENDS=	fcitx:chinese/fcitx
SCIM_RUN_DEPENDS=	${LOCALBASE}/share/scim/tables/Wubi.bin:chinese/scim-tables \
			${LOCALBASE}/lib/scim-1.0/1.4.0/IMEngine/pinyin.so:chinese/scim-pinyin

post-patch:
	@${REINPLACE_CMD} -e "s|%%X11BASE%%|${LOCALBASE}|g; \
		s|%%LOCALBASE%%|${LOCALBASE}|g" ${WRKSRC}/dot.xselector ${WRKSRC}/dot.xinitrc
	@${RM} ${WRKSRC}/dot.xselector.bak ${WRKSRC}/dot.xinitrc.bak

do-install:
	${MKDIR} ${PREFIX}/share/skel/zh_CN.eucCN
	${CP} ${WRKSRC}/* ${PREFIX}/share/skel/zh_CN.eucCN

.include <bsd.port.mk>
