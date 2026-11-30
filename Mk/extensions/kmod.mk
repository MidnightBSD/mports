# Handles common items for kernel module ports.
#
# MAINTAINER: ports@MidnightBSD.org
#
# Feature:	kmod
# Usage:	USES=kmod
# Valid ARGS:	none
#
.if !defined(_INCLUDE_USES_KMOD_MK)
_INCLUDE_USES_KMOD_MK=	yes

_USES_POST+=	kmod

.if !empty(kmod_ARGS)
IGNORE=	USES=kmod takes no arguments
.endif

.if !exists(${SRC_BASE}/sys/Makefile)
IGNORE=	requires kernel source files in ${SRC_BASE}
.endif

CATEGORIES+=	kld

SSP_UNSAFE=	kernel module supports SSP natively

KMODDIR?=	/boot/modules
.if ${KMODDIR} == /boot/kernel
KMODDIR=	/boot/modules
.endif
PLIST_SUB+=	KMODDIR="${KMODDIR:C,^/,,}"
MAKE_ENV+=	KMODDIR="${KMODDIR}" SYSDIR="${SRC_BASE}/sys" NO_XREF=yes

STRIP_CMD+=	--strip-debug # do not strip kernel symbols
.endif

.if defined(_POSTMKINCLUDED) && !defined(_INCLUDE_USES_KMOD_POST_MK)
_INCLUDE_USES_KMOD_POST_MK=	yes

.PHONY: kmod-post-install
pre-fake: ${FAKE_DESTDIR}${KMODDIR}
${FAKE_DESTDIR}${KMODDIR}:
	${MKDIR} ${.TARGET}

post-install: kmod-post-install
kmod-post-install:
# mport 2.7.2 and later (first guaranteed at __MidnightBSD_version 400003)
# handle @kld on delete: kldxref runs after the module is removed, and a
# KMODDIR other than /boot/modules is removed if empty.  Up to at least
# mport 2.8.7, @kld does nothing on install (MidnightBSD/mport#279), so
# keep an explicit kldxref for that.  Older mport releases had bugs in
# @kld, so they keep the explicit commands for both.
.if ${OSVERSION} >= 400003
	${ECHO_CMD} "@exec /usr/sbin/kldxref ${KMODDIR:S/${FAKE_DESTDIR}//}"  >> ${TMPPLIST}
	${ECHO_CMD} "@kld ${KMODDIR:S/${FAKE_DESTDIR}//}" >> ${TMPPLIST}
.else
	${ECHO_CMD} "@exec /usr/sbin/kldxref ${KMODDIR:S/${FAKE_DESTDIR}//}"  >> ${TMPPLIST}
	${ECHO_CMD} "@unexec /usr/sbin/kldxref ${KMODDIR:S/${FAKE_DESTDIR}//}" >> ${TMPPLIST}
.endif
.if defined(NO_STAGE)
	/usr/sbin/kldxref ${KMODDIR}
.endif
.if ${KMODDIR:S/${FAKE_DESTDIR}//} != /boot/modules && ${OSVERSION} < 400003
	${ECHO_CMD} "@unexec rmdir ${KMODDIR:S/${FAKE_DESTDIR}//} 2>/dev/null || true" >> ${TMPPLIST}
.endif

.endif
