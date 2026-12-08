PORTNAME=	sieve-bridge-client
DISTVERSIONPREFIX=	v
DISTVERSION=	0.2.1
CATEGORIES=	mail

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Native Messaging bridge for the Sieve Reloaded Thunderbird extension
WWW=		https://github.com/remsrc/sieve-bridge-client

LICENSE=	agpl
LICENSE_FILE=	${WRKSRC}/LICENSE.md

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}keyring>=25.0:security/py-keyring@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}SecretStorage>=3.3.3:security/py-SecretStorage@${PY_FLAVOR}

USES=		python:3.10+ python-setuptools:78
USE_GITHUB=	yes
GH_ACCOUNT=	remsrc
USE_PYTHON=	autoplist pep517 pytest

NO_ARCH=	yes
DATADIR=	${TRUE_PREFIX}/share/${PORTNAME}
SUB_FILES=	de.remsrc.sieve_bridge.json pkg-message
PLIST_FILES=	lib/mozilla/native-messaging-hosts/de.remsrc.sieve_bridge.json
PORTDATA=	addon/SieveBridgeClient.mjs addon/SieveClient.mjs
PORTDOCS=	INSTALL.md README.md

OPTIONS_DEFINE=	DOCS

post-patch:
	@${REINPLACE_CMD} -e '/^version = /s/"0\.2\.0"/"${DISTVERSION}"/' \
		${WRKSRC}/pyproject.toml
	@${REINPLACE_CMD} -e '/^__version__ = /s/"0\.2\.0"/"${DISTVERSION}"/' \
		${WRKSRC}/src/sieve_bridge/__init__.py

post-install:
	@${MKDIR} ${FAKE_DESTDIR}${TRUE_PREFIX}/lib/mozilla/native-messaging-hosts
	${INSTALL_DATA} ${WRKDIR}/de.remsrc.sieve_bridge.json \
		${FAKE_DESTDIR}${TRUE_PREFIX}/lib/mozilla/native-messaging-hosts
	@${MKDIR} ${FAKE_DESTDIR}${DATADIR}/addon
	cd ${WRKSRC} && ${INSTALL_DATA} ${PORTDATA} ${FAKE_DESTDIR}${DATADIR}/addon

post-install-DOCS-on:
	@${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}
	cd ${WRKSRC} && ${INSTALL_DATA} ${PORTDOCS} ${FAKE_DESTDIR}${DOCSDIR}

.include <bsd.port.mk>
