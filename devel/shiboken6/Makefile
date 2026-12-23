PORTNAME=	shiboken6
DISTVERSION=	${PYSIDE6_VERSION}
PORTREVISION=	2
CATEGORIES=	devel
MASTER_SITES=	QT/official_releases/QtForPython/pyside6/PySide6-${DISTVERSION}-src
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	pyside-setup-everywhere-src-${DISTVERSION}
DIST_SUBDIR=	KDE/Qt/${PYSIDE6_VERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Python binding generator for C++ libraries
WWW=		http://qt-project.org

LICENSE=	gpl2 lgpl2.1 lgpl3
LICENSE_COMB=	multi

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}shiboken6-tools>=${PYSIDE6_VERSION}:devel/shiboken6-tools@${PY_FLAVOR}

USES=		cmake compiler:c++17-lang python qt:6 tar:xz
USE_LDCONFIG=	${PREFIX}/${PORTNAME} ${PREFIX}/lib
USE_PYTHON=	flavors

CMAKE_ARGS=	-DCMAKE_CXX_STANDARD_LIBRARIES=-lexecinfo \
		-DUSE_PYTHON_VERSION=${PYTHON_VER} \
		-DBUILD_TESTS:BOOL=false

DOCS_BINARY_ALIAS=	sphinx-build=sphinx-build-3.12

WRKSRC_SUBDIR=	sources/shiboken6
PLIST_SUB=	PYTHON_MAJOR_VER=${PYTHON_MAJOR_VER} \
		SHLIB_VER=${DISTVERSION:R} \
		SHLIB_VERSION=${DISTVERSION}

OPTIONS_DEFINE=		DOCS NUMPY
OPTIONS_DEFAULT=	NUMPY

DOCS_BUILD_DEPENDS=	py312-furo>0:textproc/py-furo@py312 \
			py312-myst-parser>0:textproc/py-myst-parser@py312 \
			py312-sphinx>0:textproc/py-sphinx@py312 \
			py312-sphinx-copybutton>0:textproc/py-sphinx-copybutton@py312 \
			py312-sphinx-design>0:textproc/py-sphinx-design@py312
DOCS_ALL_TARGET=	all doc
DOCS_PORTDOCS=		*

NUMPY_BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR}
NUMPY_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR}
NUMPY_CMAKE_ON=		-DNUMPY_INCLUDE_DIR:PATH="${PYTHON_SITELIBDIR}/numpy/_core/include"

post-install:
	${RM} ${PREFIX}/bin/shiboken_tool.py
	${PYTHON_CMD} ${PYTHON_LIBDIR}/compileall.py \
		-f -d ${PYTHONPREFIX_SITELIBDIR}/${PORTNAME} \
		${FAKE_DESTDIR}${PYTHONPREFIX_SITELIBDIR}/${PORTNAME}
	${PYTHON_CMD} -O ${PYTHON_LIBDIR}/compileall.py \
		-f -d ${PYTHONPREFIX_SITELIBDIR}/${PORTNAME} \
		${FAKE_DESTDIR}${PYTHONPREFIX_SITELIBDIR}/${PORTNAME}

post-install-DOCS-on:
	@${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}/html
	(cd ${BUILD_WRKSRC}/doc/html; ${COPYTREE_SHARE} . ${FAKE_DESTDIR}${DOCSDIR}/html)

.include <bsd.port.mk>
