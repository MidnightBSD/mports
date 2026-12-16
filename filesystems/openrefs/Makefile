PORTNAME=	openrefs
DISTVERSION=	2026.10.23
CATEGORIES=	filesystems
MASTER_SITES=	https://github.com/unsound/openrefs/releases/download/${DISTVERSION}/
PKGNAMEPREFIX=	fusefs-
DISTNAME=	refsprogs-${DISTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Read-only FUSE driver and tools for Microsoft ReFS volumes
WWW=		https://github.com/unsound/openrefs

LICENSE=	gpl2+
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		fuse iconv libtool localbase pkgconfig
USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--disable-fuse3
LIBS+=		${ICONV_LIB}
INSTALL_TARGET=	install-strip

DOCSDIR=	${PREFIX}/share/doc/refsprogs
PORTDOCS=	AUTHORS COPYING ChangeLog NEWS README

OPTIONS_DEFINE=	DOCS

post-patch-DOCS-off:
	@${REINPLACE_CMD} -e 's|^doc_DATA = .*|doc_DATA =|' ${WRKSRC}/Makefile.in

.include <bsd.port.mk>
