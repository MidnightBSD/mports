# based on yuri@freebsd.org's port

PORTNAME=	zoom
DISTVERSION=	5.3.465578.0920
PORTREVISION=	3
CATEGORIES=	net-im net-p2p
MASTER_SITES=	https://zoom.us/client/${DISTVERSION}/
PKGNAMESUFFIX=	-video-conferencing-client
DISTNAME=	zoom_x86_64.pkg

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Zoom videoconferencing client (CAVEAT: Sound doesn't yet work)
WWW=		https://zoom.us/

LICENSE=	other

USES=		cpe desktop-file-utils linux tar:xz
USE_LINUX=	alsalib alsa-plugins-oss atk cairo-gobject dbuslibs fontconfig freetype gdkpixbuf2 gtk3 libdrm libglvnd pango xcb-util xorglibs # pulseaudio-libs (asserts under the linux emulator)

NO_BUILD=	yes

PLIST_SUB=	LINUXBASE=${LINUXBASE}

LINUX_NVIDIA_LIBS_AVAILABLE=	linux-nvidia-libs  linux-nvidia-libs-304 linux-nvidia-libs-340 linux-nvidia-libs-390

OPTIONS_RADIO=				PREINSTALL_GL_DRIVER
OPTIONS_RADIO_PREINSTALL_GL_DRIVER=	${LINUX_NVIDIA_LIBS_AVAILABLE:tu:S/-/_/g}

PREINSTALL_GL_DRIVER_DESC=		Install OpenGL libraries for your system:

.for p in ${LINUX_NVIDIA_LIBS_AVAILABLE}
${p:tu:S/-/_/g}_DESC=			NVidia libraries x11/${p}
${p:tu:S/-/_/g}_RUN_DEPENDS=		${p}>0:x11/${p}
.endfor

do-install:
	${MKDIR} ${LINUXBASE}
	cd ${WRKDIR} && ${CP} -r opt ${LINUXBASE}
	(echo "#!/bin/sh"; \
	  echo ""; \
	  echo "LD_LIBRARY_PATH=${LINUXBASE_REL}/opt/zoom ${LINUXBASE_REL}/opt/zoom/zoom \"$$"@"\"" \
	) > ${PREFIX}/bin/${PORTNAME}
	${REINPLACE_CMD} -i '' -e 's|${FAKE_DESTDIR}||g' ${PREFIX}/bin/${PORTNAME}
	${CHMOD} +x ${PREFIX}/bin/${PORTNAME}
	${INSTALL_DATA} ${WRKDIR}/usr/share/applications/Zoom.desktop ${PREFIX}/share/applications
	${REINPLACE_CMD} -i '' -e 's|/usr/bin/zoom|${LOCALBASE}/bin/zoom|' ${PREFIX}/share/applications/Zoom.desktop
	${INSTALL_DATA} ${WRKDIR}/usr/share/pixmaps/Zoom.png ${PREFIX}/share/pixmaps/Zoom.png

.include <bsd.port.pre.mk>

# CentOS 7 ships xcb-util-image and xcb-util-keysyms separately;
# Rocky Linux 9's xcb-util package includes them.
.if ${linux_ARGS} == c7
RUN_DEPENDS+=	linux-c7-xcb-util-image>0:x11/linux-c7-xcb-util-image \
		linux-c7-xcb-util-keysyms>0:x11/linux-c7-xcb-util-keysyms
.endif

.include <bsd.port.post.mk>
