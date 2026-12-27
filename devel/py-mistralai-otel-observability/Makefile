PORTNAME=	mistralai-otel-observability
PORTVERSION=	0.6.1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	mistralai_otel_observability-${PORTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	OpenTelemetry observability SDK for Mistral AI applications
WWW=		https://docs.mistral.ai/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>=0:devel/py-hatchling@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}uv-dynamic-versioning>=0:devel/py-uv-dynamic-versioning@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}opentelemetry-api>=1.45.1<2:devel/py-opentelemetry-api@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-exporter-otlp-proto-http>=1.30.0<2:devel/py-opentelemetry-exporter-otlp-proto-http@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-sdk>=1.30.0<2:devel/py-opentelemetry-sdk@${PY_FLAVOR}

USES=		python:3.12+
USE_PYTHON=	allflavors autoplist concurrent pep517

MAKE_ENV+=	UV_DYNAMIC_VERSIONING_BYPASS=${PORTVERSION}
NO_ARCH=	yes

.include <bsd.port.mk>
