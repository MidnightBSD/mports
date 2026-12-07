PORTNAME=	watchfiles
PORTVERSION=	1.3.0
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Simple, modern and high performance file watching and code reload in python
WWW=		https://watchfiles.helpmanual.io/ \
		https://github.com/samuelcolvin/watchfiles

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=0.14.16<2:devel/py-maturin@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}anyio>=3.0.0:devel/py-anyio@${PY_FLAVOR}

USES=		cargo dos2unix python
USE_PYTHON=	allflavors autoplist concurrent pep517

CARGO_BUILD=	no
CARGO_INSTALL=	no

MAKE_ENV+=	${CARGO_ENV}

.include <bsd.port.mk>
