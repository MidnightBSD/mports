PORTEPOCH=	0
PKGNAMEPREFIX=	gimp-
PKGNAMESUFFIX=	# empty

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Gimp print plug-in

MASTERDIR=	${.CURDIR}/../../print/gutenprint

GUT_SLAVE=	gimp
USE_LDCONFIG=	yes
PLIST=	${.CURDIR}/pkg-plist

.include "${MASTERDIR}/Makefile"

# The master Makefile sets PORTREVISION unconditionally.
PORTREVISION=	2
