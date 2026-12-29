PORTNAME=	rsync
DISTVERSION=	3.5.3
CATEGORIES=	net
MASTER_SITES=	https://www.mirrorservice.org/sites/rsync.samba.org/src/ \
		http://rsync.mirror.garr.it/src/ \
		http://www.mirrorservice.org/sites/rsync.samba.org/src/ \
		https://download.samba.org/pub/rsync/src/

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Network file distribution/synchronization utility
WWW=		https://rsync.samba.org/

LICENSE=	gpl3+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	liblz4.so:archivers/liblz4 \
		libxxhash.so:devel/xxhash \
		libzstd.so:archivers/zstd

USES=		autoreconf:build cpe python shebangfix ssl
CPE_VENDOR=	samba
CPE_PRODUCT=	rsync
PYTHON_NO_DEPENDS=	yes
USE_RC_SUBR=	rsyncd

SHEBANG_FILES=	support/rrsync testsuite/runtests.py

GNU_CONFIGURE=		yes
CONFIGURE_TARGET=	${ARCH}-portbld-freebsd13.4
USE_RC_SUBR=		rsyncd
SUB_LIST=		NAME=rsyncd

INSTALL_TARGET=	install-strip
TEST_TARGET=	check

CONFIGURE_ARGS=	--disable-debug \
		--disable-md2man \
		--enable-ipv6 \
		--with-rsyncd-conf=${ETCDIR}/rsyncd.conf
CPPFLAGS+=	-I${LOCALBASE}/include
LDFLAGS+=	-L${LOCALBASE}/lib

SUB_LIST=	NAME=rsyncd

PORTDOCS=	NEWS.md README.md csprotocol.txt tech_report.tex

# define options
OPTIONS_DEFINE=		DOCS ICONV IDN POPT_PORT SSH ZLIB_BASE
OPTIONS_DEFAULT=	ICONV SSH ZLIB_BASE
OPTIONS_RADIO=		PTS

# options provided upstream
POPT_PORT_DESC=	Use popt from devel/popt instead of bundled one
PTS_DESC=	Functionality provided by third party patches
SSH_DESC=	Use SSH instead of RSH

ZLIB_BASE_DESC=	Use zlib from base instead of bundled one

ICONV_USES=		iconv:translit
ICONV_CONFIGURE_ENABLE=	iconv iconv-open

IDN_LIB_DEPENDS=	libidn2.so:dns/libidn2
IDN_CONFIGURE_ENABLE=	idn

POPT_PORT_LIB_DEPENDS=		libpopt.so:devel/popt
POPT_PORT_CONFIGURE_OFF=	--with-included-popt

SSH_CONFIGURE_ON=	--with-rsh=ssh
SSH_CONFIGURE_OFF=	--with-rsh=rsh

ZLIB_BASE_CONFIGURE_ON=	--with-included-zlib=no

.include <bsd.port.pre.mk>

.if empty(ICONV_LIB) || !${PORT_OPTIONS:MICONV}
CONFIGURE_ARGS+=	ac_cv_search_libiconv_open=no
.endif

post-patch:
	@${REINPLACE_CMD} -e 's:/etc/rsync/:${ETCDIR}/:g' \
					  -e 's:/etc/rsyncd:${ETCDIR}/rsyncd:g' \
					  -e 's:/etc/letsencrypt:${PREFIX}/etc/letsencrypt:g' \
					  ${WRKSRC}/rsync.1 ${WRKSRC}/rsyncd.conf.5
	@${REINPLACE_CMD} -e 's|/usr/bin/rsync|${PREFIX}/bin/rsync|g' ${WRKSRC}/support/rrsync

pre-configure:
	@(cd ${WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_CMD} -f prepare-source.mak)

post-install:
	@${MKDIR} ${ETCDIR}
	${INSTALL_DATA} ${FILESDIR}/rsyncd.conf.sample ${ETCDIR}/
	${INSTALL_SCRIPT} ${WRKSRC}/support/rrsync ${PREFIX}/sbin

post-install-DOCS-on:
	@${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S,^,${WRKSRC}/,} ${FAKE_DESTDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/support/rrsync.1.md ${FAKE_DESTDIR}${DOCSDIR}

.include <bsd.port.post.mk>
