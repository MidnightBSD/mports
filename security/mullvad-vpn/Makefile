PORTNAME=	mullvad-vpn
DISTVERSION=	2026.6
CATEGORIES=	security net

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Daemon and command line client for the Mullvad VPN service
WWW=		https://mullvad.net/vpn

LICENSE=	gpl3+
LICENSE_FILE=	${WRKSRC}/LICENSE.md

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	only tested on amd64

BUILD_DEPENDS=	protoc:devel/protobuf

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	mullvad
GH_PROJECT=	mullvadvpn-app
USE_RC_SUBR=	mullvad_daemon mullvad_early_boot

CARGO_BUILD_ARGS=	--package=mullvad-cli --package=mullvad-daemon \
			--package=mullvad-exclude \
			--package=mullvad-problem-report \
			--package=mullvad-setup
CARGO_INSTALL=		no
CARGO_TEST=		no
CARGO_ENV=		MULLVAD_COMMIT_DATE=2026-11-13

USERS=		mullvad-exclude
GROUPS=		mullvad-exclude

SUB_FILES=	pkg-message

post-patch:
	@${REINPLACE_CMD} -e 's|%%PREFIX%%|${PREFIX}|' \
		${WRKSRC}/mullvad-paths/src/resources.rs \
		${WRKSRC}/mullvad-paths/src/settings.rs

# PREFIX already includes FAKE_DESTDIR during fake; do not prepend STAGEDIR.
do-install:
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/release/mullvad \
		${CARGO_TARGET_DIR}/release/mullvad-exclude \
		${CARGO_TARGET_DIR}/release/mullvad-problem-report \
		${PREFIX}/bin
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/release/mullvad-daemon \
		${CARGO_TARGET_DIR}/release/mullvad-setup \
		${PREFIX}/sbin
	@${MKDIR} ${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/dist-assets/relays/relays.json ${DATADIR}
.for sh in bash fish zsh
	${CARGO_TARGET_DIR}/release/mullvad shell-completions ${sh} ${WRKDIR}
.endfor
	@${MKDIR} ${PREFIX}/share/bash-completion/completions \
		${PREFIX}/share/fish/vendor_completions.d \
		${PREFIX}/share/zsh/site-functions
	${INSTALL_DATA} ${WRKDIR}/mullvad.bash \
		${PREFIX}/share/bash-completion/completions/mullvad
	${INSTALL_DATA} ${WRKDIR}/mullvad.fish \
		${PREFIX}/share/fish/vendor_completions.d
	${INSTALL_DATA} ${WRKDIR}/_mullvad \
		${PREFIX}/share/zsh/site-functions

.include <bsd.port.mk>
