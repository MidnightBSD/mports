PORTNAME=	junie
DISTVERSION=	4289.3
CATEGORIES=	ai linux
MASTER_SITES=	https://github.com/JetBrains/junie/releases/download/${DISTVERSION}/
DISTNAME=	junie-release-${DISTVERSION}-linux-amd64

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	JetBrains Junie coding agent CLI (via Linux emulation)
WWW=		https://junie.jetbrains.com/

LICENSE=	JUNIE
LICENSE_NAME=	JetBrains AI Service Terms
LICENSE_TEXT=	Use of Junie is subject to the JetBrains AI Service Terms at \
		https://www.jetbrains.com/legal/docs/terms/jetbrains-ai-service/
LICENSE_PERMS=	no-dist-mirror no-dist-sell no-pkg-mirror no-pkg-sell auto-accept

RESTRICTED=	Redistribution is subject to JetBrains terms

USES=		linux:rl9 zip
USE_LINUX=	base

ONLY_FOR_ARCHS=		amd64
ONLY_FOR_ARCHS_REASON=	Only the Linux amd64 distribution is supported

NO_BUILD=	yes
NO_WRKSUBDIR=	yes
SUB_FILES=	junie
PLIST_SUB=	PORTVERSION=${PORTVERSION}

do-install:
	${MKDIR} ${PREFIX}/lib/linux-junie
	${CP} -Rp ${WRKSRC}/junie-app ${PREFIX}/lib/linux-junie/
	${INSTALL_SCRIPT} ${WRKDIR}/junie ${PREFIX}/bin/junie

.include <bsd.port.mk>
