# Note to committers:
# With each version update, a new maven repository must be created
# and distributed so build is repeatable and cluster-safe.

PORTNAME=	snappy
DISTVERSIONPREFIX=	v
DISTVERSION=	1.1.10.8
PORTREVISION=	2
CATEGORIES=	archivers java
MASTER_SITES=	FREEBSD_LOCAL/otis:deps \
		FREEBSD_LOCAL/vvd:deps
PKGNAMESUFFIX=	java
DISTFILES=	${PORTNAME}-${PKGNAMESUFFIX}-repository-${DISTVERSION}.tar.xz:deps
EXTRACT_ONLY=	${DISTFILE_DEFAULT} \
		${PORTNAME}-${PKGNAMESUFFIX}-repository-${DISTVERSION}.tar.xz \
		${DISTFILE_google_benchmark} \
		${DISTFILE_google_googletest}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Fast compressor/decompressor library
WWW=		https://github.com/xerial/snappy-java

LICENSE=	Apache-2.0

BUILD_DEPENDS=	sbt:devel/sbt

USES=		cmake:indirect gmake java:build

USE_GITHUB=	yes
GH_ACCOUNT=	xerial
GH_PROJECT=	snappy-java
GH_TUPLE=	google:snappy:${DISTVERSION:R}:google \
		google:benchmark:v1.7.1:google_benchmark/google_benchmark \
		google:googletest:v1.13.0:google_googletest/google_googletest \
		kiyo-masui:bitshuffle:${BITSHUFFLE_V}:masui

USE_LDCONFIG=	yes
MAKE_ARGS+=	CXX="${CXX}" SNAPPY_CMAKE_OPTS="-DCMAKE_POLICY_VERSION_MINIMUM=3.5"
TEST_TARGET=	test
BITSHUFFLE_V=	0.3.4

PLIST_FILES=	${JAVAJARDIR}/snappy-java.jar \
		lib/libsnappyjava.so

.include <bsd.port.pre.mk>

post-extract:
	${MKDIR} ${WRKSRC}/target
	${RM} ${WRKSRC}/sbt
	${CP} ${DISTDIR}/${DISTFILE_google} ${WRKSRC}/target/snappy-${PORTVERSION:R}${EXTRACT_SUFX}
	${CP} ${DISTDIR}/${DISTFILE_masui} ${WRKSRC}/target/bitshuffle-${BITSHUFFLE_V}${EXTRACT_SUFX}
	(cd ${WRKSRC}/google_benchmark && \
		${COPYTREE_SHARE} . ${WRKSRC}/target/snappy-${PORTVERSION:R}/third_party/benchmark)
	(cd ${WRKSRC}/google_googletest && \
		${COPYTREE_SHARE} . ${WRKSRC}/target/snappy-${PORTVERSION:R}/third_party/googletest)

do-build:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		JAVA_HOME=${JAVA_HOME} PATH=${JAVA_HOME}/bin:${PATH} \
		${MAKE_CMD} ${MAKE_ARGS} SBT_IVY_HOME=${WRKDIR}/repository \
			SBT_BOOT_DIR=${WRKDIR}/sbt_boot SBT_GLOBAL_DIR=${WRKDIR}/sbt_global

do-test:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		JAVA_HOME=${JAVA_HOME} PATH=${JAVA_HOME}/bin:${PATH} \
		${MAKE_CMD} ${MAKE_ARGS} SBT_IVY_HOME=${WRKDIR}/repository SBT_BOOT_DIR=${WRKDIR}/sbt_boot SBT_GLOBAL_DIR=${WRKDIR}/sbt_global test

.if ${OPSYS} == MidnightBSD
. if ${ARCH} == amd64
PLATFORM_DIR_SUFFIX=	MidnightBSD-x86_64
. elif ${ARCH} == i386
PLATFORM_DIR_SUFFIX=	MidnightBSD-x86
. elif ${ARCH} == aarch64
PLATFORM_DIR_SUFFIX=	MidnightBSD-aarch64
. elif ${ARCH} == armv6 || ${ARCH} == armv7
PLATFORM_DIR_SUFFIX=	MidnightBSD-arm
.	else
PLATFORM_DIR_SUFFIX=	Default
. endif
.else
PLATFORM_DIR_SUFFIX=	Default
.endif

do-install:
	${INSTALL_DATA} ${WRKSRC}/target/snappy-java-*.jar \
		${JAVAJARDIR}/snappy-java.jar
	${INSTALL_LIB} ${WRKSRC}/target/snappy-${DISTVERSION:R}-${PLATFORM_DIR_SUFFIX}/libsnappyjava.so \
		${FAKE_DESTDIR}${LOCALBASE}/lib

.include <bsd.port.post.mk>
