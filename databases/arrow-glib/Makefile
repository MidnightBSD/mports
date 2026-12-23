PORTNAME=	arrow
PORTVERSION=	21.0.0
PORTREVISION=	3
CATEGORIES=	databases
MASTER_SITES=	APACHE/arrow/arrow-${PORTVERSION}/
PKGNAMESUFFIX=	-glib
DISTNAME=	apache-arrow-${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	C API wrapper library for Arrow C++
WWW=		https://arrow.apache.org/ \
		https://github.com/apache/arrow/tree/master/c_glib

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/../LICENSE.txt

BUILD_DEPENDS=	arrow>=${PORTVERSION}<${PORTVERSION}.99:databases/arrow
LIB_DEPENDS=	libarrow.so:databases/arrow
TEST_DEPENDS=	${LOCALBASE}/bin/bash:shells/bash \
		${RUBY}:${RUBY_PORT} \
		rubygem-gobject-introspection>=0:devel/rubygem-gobject-introspection \
		rubygem-test-unit>=0:devel/rubygem-test-unit

USES=		compiler:c++17-lang gnome meson pkgconfig python:build ruby:none
USE_LDCONFIG=	yes
USES+=	cpe
CPE_VENDOR=	apache
USE_GNOME=	introspection

BINARY_ALIAS=	python3=${PYTHON_CMD}
TEST_ENV+=	RUBY=${RUBY}
MESON_ARGS=	--default-library=both \
		-Darrow_cpp_build_dir='' \
		-Darrow_cpp_build_type='release' \
		-Ddoc=false \
		-Dgtk_doc=false \
		-Dsource_reference='main' \
		-Dvapi=false
WRKSRC_SUBDIR=	c_glib

PLIST_SUB=	SHLIB_MAJOR=${PORTVERSION:R:R}0${PORTVERSION:R:E} \
		SHLIB_MINOR=${PORTVERSION:E}

.include <bsd.port.mk>
