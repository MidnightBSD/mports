PORTNAME=	rustymusic
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.0
CATEGORIES=	audio

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Command-line music player using OSS audio
WWW=		https://github.com/MidnightBSD/rustymusic

LICENSE=	bsd2 MPL20
LICENSE_COMB=	multi
LICENSE_FILE_bsd2=	${WRKSRC}/LICENSE
LICENSE_FILE_MPL20=	${WRKSRC_crate_symphonia}/LICENSE
LICENSE_DISTFILES_MPL20=	${CARGO_CRATES:Msymphonia*:S|^|rust/crates/|:S|$|.crate|}

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	MidnightBSD

post-install:
	${INSTALL_MAN} ${WRKSRC}/rustymusic.1 ${PREFIX}/share/man/man1/
	${MKDIR} ${PREFIX}/share/doc/rustymusic
	${INSTALL_DATA} ${WRKSRC_crate_symphonia}/LICENSE ${PREFIX}/share/doc/rustymusic/MPL-2.0.txt
	${INSTALL_DATA} ${FILESDIR}/symphonia-source.txt ${PREFIX}/share/doc/rustymusic/

.include <bsd.port.mk>
