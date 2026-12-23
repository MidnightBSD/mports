PORTNAME=	libpaho-mqtt3
PORTVERSION=	1.3.13
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	net devel

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Eclipse Paho C Client Library for the MQTT Protocol
WWW=		https://github.com/eclipse/paho.mqtt.c

LICENSE=	epl
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake ssl
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	eclipse
GH_PROJECT=	paho.mqtt.c

CMAKE_ARGS+=	-DPAHO_WITH_SSL=BOOL:TRUE

post-install:
	${INSTALL_MAN} ${WRKSRC}/doc/man/man1/*.1 ${PREFIX}/share/man/man1

.include <bsd.port.mk>
