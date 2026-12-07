PORTNAME=	gtk-doc
DISTVERSION=	1.36.1
PORTREVISION=	1
CATEGORIES=	textproc
MASTER_SITES=	GNOME
DIST_SUBDIR=	gnome

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Documentation generator for GLib/GTK based code
WWW=		https://gitlab.gnome.org/GNOME/gtk-doc

LICENSE=	gpl2+
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pygments>0:textproc/py-pygments@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}parameterized>0:devel/py-parameterized@${PY_FLAVOR} \
		docbook-xml>0:textproc/docbook-xml \
		docbook-xsl>0:textproc/docbook-xsl
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pygments>0:textproc/py-pygments@${PY_FLAVOR} \
		docbook-xml>0:textproc/docbook-xml \
		docbook-xsl>0:textproc/docbook-xsl
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}lxml>0:devel/py-lxml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}parameterized>0:devel/py-parameterized@${PY_FLAVOR}

USES=		gnome meson python pkgconfig tar:xz
USE_GNOME=	glib20 libxslt

MESON_ARGS=	-Dyelp_manual=false

NO_ARCH=	yes
TEST_ENV=	CC=${CC}

post-patch:
	@${REINPLACE_CMD} -e "s|find_installation('python3'|find_installation('${PYTHON_CMD}'|" \
		${WRKSRC}/meson.build

post-install:
	${PYTHON_CMD:S,${FAKE_DESTDIR},,} ${PYTHON_LIBDIR}/compileall.py \
		-f -d ${DATADIR:S,${FAKE_DESTDIR},,}/python/gtkdoc \
		${DATADIR}/python/gtkdoc
	${PYTHON_CMD:S,${FAKE_DESTDIR},,} -O ${PYTHON_LIBDIR}/compileall.py \
		-f -d ${DATADIR:S,${FAKE_DESTDIR},,}/python/gtkdoc \
		${DATADIR}/python/gtkdoc

.include <bsd.port.mk>
