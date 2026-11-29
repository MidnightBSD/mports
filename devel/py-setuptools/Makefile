PORTNAME=	setuptools
PORTVERSION=	63.1.0
PORTREVISION=	6
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DIST_SUBDIR=	python

PATCH_SITES=	https://github.com/pypa/${PORTNAME}/commit/
PATCHFILES=	6653e747c3815b140156249205397ef3719581ee.patch:-p1

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Python packages installer
WWW=		https://github.com/pypa/setuptools \
		https://pypi.org/project/setuptools/

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}wheel044<0.46.0:devel/py-wheel044@${PY_FLAVOR}

USES=		cpe python
USE_PYTHON=	allflavors autoplist concurrent pep517 # pytest to return later

CPE_VENDOR=	python

NO_ARCH=	yes

# version.py falls back to 'unknown' when no setuptools is installed;
# setuptools plugins importing wheel>=0.45 then fail on int('unknown').
post-patch:
	@${REINPLACE_CMD} -e "s|__version__ = 'unknown'|__version__ = '${PORTVERSION}'|" \
		${WRKSRC}/setuptools/version.py

.include <bsd.port.mk>
