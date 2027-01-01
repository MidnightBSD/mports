PORTNAME=	openexr
PORTVERSION=	3.5.5
PORTREVISION=	1
CATEGORIES=	graphics devel

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	High dynamic-range (HDR) image file format
WWW=		https://openexr.com/

# bsd2 covers the bundled OpenJPH
LICENSE=	bsd3 bsd2
LICENSE_COMB=	multi
LICENSE_FILE_bsd3=	${WRKSRC}/LICENSE.md
LICENSE_FILE_bsd2=	${WRKSRC}/external/OpenJPH/LICENSE

# exact libImath version required to avoid hard-to-debug issues
LIB_DEPENDS=	libImath-3_1.so.29:math/Imath \
		libdeflate.so:archivers/libdeflate \
		libzstd.so:archivers/zstd

USES=		cmake compiler:c++14-lang cpe pathfix pkgconfig

USE_GITHUB=	yes
GH_TUPLE=	AcademySoftwareFoundation:openexr:v${PORTVERSION}

USE_LDCONFIG=	yes
CMAKE_ARGS+=	-DCMAKE_DEBUG_POSTFIX=
# 3.5 needs OpenJPH >= 0.32, which is newer than graphics/openjph.  Always use
# the bundled copy (symbols are renamed upstream to avoid clashes).
CMAKE_ON=	OPENEXR_FORCE_INTERNAL_OPENJPH
# the test suite downloads images at build time
CMAKE_OFF=	BUILD_TESTING \
		OPENEXR_TEST_LIBRARIES \
		OPENEXR_TEST_PYTHON \
		OPENEXR_TEST_TOOLS
# must be linked with -l{thr|pthread} explicitly
LDFLAGS+=	-lpthread

_MAJORVER=	3_5
_VER=		34

NO_TEST=	yes

PLIST_SUB+=	MAJORVER=${_MAJORVER} \
		VER=${_VER} \
		REL=${PORTVERSION}

PORTDOCS=	*
PORTEXAMPLES=	*

OPTIONS_DEFINE=	DOCS EXAMPLES
OPTIONS_SUB=	yes

DOCS_BUILD_DEPENDS=	help2man:misc/help2man
DOCS_CMAKE_BOOL=	OPENEXR_INSTALL_DOCS
EXAMPLES_CMAKE_BOOL=	OPENEXR_BUILD_EXAMPLES

_DOCSRCDIR1=	${WRKSRC}
_DOC_FILES1=	CHANGES.md CONTRIBUTING.md GOVERNANCE.md LICENSE.md SECURITY.md \
		CODE_OF_CONDUCT.md CONTRIBUTORS.md README.md

.include <bsd.mport.options.mk>

.if ${ARCH} != amd64
CMAKE_ON+=	OJPH_DISABLE_SIMD
.endif

post-install-DOCS-on:
	@${MKDIR} ${FAKE_DESTDIR}${DOCSDIR}
	${INSTALL_DATA} ${_DOC_FILES1:S|^|${_DOCSRCDIR1}/|} ${FAKE_DESTDIR}${DOCSDIR}

post-install-EXAMPLES-on:
	${MV} \
		${FAKE_DESTDIR}${PREFIX}/share/doc/OpenEXR/examples/ ${FAKE_DESTDIR}${EXAMPLESDIR}
	@${RMDIR} ${FAKE_DESTDIR}${PREFIX}/share/doc/OpenEXR 2>/dev/null || :

.include <bsd.port.mk>
