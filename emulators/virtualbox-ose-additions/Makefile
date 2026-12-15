PORTNAME=	virtualbox-ose
DISTVERSION=	7.2.22
PORTREVISION?=	0
CATEGORIES=	emulators
MASTER_SITES=	https://download.virtualbox.org/virtualbox/${DISTVERSION}/
PKGNAMESUFFIX?=	-additions
DISTNAME=	VirtualBox-${DISTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	VirtualBox additions for FreeBSD guests

PORTSCOUT=	limit:^7\.2\.
WWW=		https://www.virtualbox.org/

LICENSE=	gpl3
LICENSE_FILE=	${WRKSRC}/COPYING

FAKE_OPTS=      trueprefix

ONLY_FOR_ARCHS=	amd64
USES=		compiler:c++17-lang cpe kmod tar:bzip2
USE_RC_SUBR=	vboxguest vboxservice

BUILD_DEPENDS=	yasm:devel/yasm \
		kmk:devel/kBuild \
		xsltproc:textproc/libxslt

CPE_VENDOR=	oracle
CPE_PRODUCT=	vm_virtualbox

PATCHDIR=	${.CURDIR}/../${PORTNAME}/files
WRKSRC=		${WRKDIR}/VirtualBox-${DISTVERSION}
EXTRACT_AFTER_ARGS=	--exclude tools/*.x86 \
			--exclude tools/*.amd64 \
			--exclude Firmware \
			--exclude kBuild/bin \
			--no-same-owner --no-same-permissions
MAKE_JOBS_UNSAFE=	yes

HAS_CONFIGURE=	yes
CONFIGURE_ARGS+=	--disable-alsa \
			--disable-docs \
			--disable-libvpx \
			--disable-opengl \
			--disable-pulse \
			--disable-python \
			--disable-sdl-ttf \
			--disable-xpcom
CONFIGURE_ARGS+=	--nofatal --with-gcc="${CC}" --with-g++="${CXX}"

CONFLICTS_INSTALL=	virtualbox-ose \
			virtualbox-ose-additions-devel \
			virtualbox-ose-additions-legacy \
			virtualbox-ose-devel \
			virtualbox-ose-legacy \
			virtualbox-ose-lite \
			virtualbox-ose-nox11

OPTIONS_DEFINE=	DBUS DEBUG X11
OPTIONS_DEFAULT=	DBUS X11
OPTIONS_SUB=	yes

DBUS_CONFIGURE_OFF=	--disable-dbus
DBUS_LIB_DEPENDS=	libdbus-1.so:devel/dbus
DEBUG_CONFIGURE_ON=	--build-debug
DEBUG_VARS=		KMK_BUILDTYPE=debug
DEBUG_VARS_OFF=		KMK_BUILDTYPE=release
X11_BUILD_DEPENDS=	${LOCALBASE}/include/xorg/compiler.h:x11-servers/xorg-server
X11_RUN_DEPENDS=	xrandr:x11/xrandr
X11_USE=		XORG=x11,xcursor,xext,xorgproto,xmu,xrandr,xt
X11_USES=		pkgconfig xorg
X11_VARS=		VBOX_WITH_X11=1
X11_VARS_OFF=		VBOX_WITH_X11=

.include <bsd.mport.options.mk>

.if ${SLAVE_PORT} == no
CONFLICTS_INSTALL+=	virtualbox-ose-additions-nox11
.else
CONFLICTS_INSTALL+=	virtualbox-ose-additions
.endif

VIDEODIR=	${PREFIX}/lib/xorg/modules/drivers
INPUTDIR=	${PREFIX}/lib/xorg/modules/input

VBOX_BIN=	${WRKSRC}/out/${KMK_ARCH}/${KMK_BUILDTYPE}/bin/additions
VBOX_SBINS=	VBoxControl \
		VBoxService \
		mount_vboxvfs

BUILD_WRKSRC=	${VBOX_BIN}/src

KMK_ARCH=	freebsd.${ARCH:S/i386/x86/}
KMK_CONFIG+=	VBOX_LIBPATH_X11=${LOCALBASE} VBOX_FREEBSD_SRC=${SRC_BASE}/sys VBOX_ONLY_ADDITIONS=1

.include <bsd.port.pre.mk>

post-patch:
	@${ECHO_CMD} 'VBOX_WITH_DRAG_AND_DROP = ${VBOX_WITH_X11}' >> \
	    ${WRKSRC}/LocalConfig.kmk
	@${ECHO_CMD} 'VBOX_WITH_DRAG_AND_DROP_GH = ${VBOX_WITH_X11}' >> \
	    ${WRKSRC}/LocalConfig.kmk
	@${ECHO_CMD} 'VBOX_WITH_X11_ADDITIONS = ${VBOX_WITH_X11}' >> \
	    ${WRKSRC}/LocalConfig.kmk
	@${ECHO_CMD} 'VBOX_GCC_std = -std=c++11' >> ${WRKSRC}/LocalConfig.kmk
	@${ECHO_CMD} 'CXXDEFS += _LIBCPP_ENABLE_CXX17_REMOVED_AUTO_PTR' >> \
	    ${WRKSRC}/LocalConfig.kmk
.if ${COMPILER_TYPE} == clang
	@${REINPLACE_CMD} -e 's| -finline-limit=8000||' \
	    -e 's| -fno-merge-constants||' \
	    -e 's| -mno-align-long-strings||' \
	    -e 's| -mpreferred-stack-boundary=2||' ${WRKSRC}/Config.kmk
.endif
	@${REINPLACE_CMD} -e 's|/usr/local|${LOCALBASE}|g' \
	    ${WRKSRC}/Config.kmk ${WRKSRC}/configure \
	    ${WRKSRC}/kBuild/header.kmk ${WRKSRC}/kBuild/units/qt4.kmk \
	    ${WRKSRC}/kBuild/units/qt5.kmk ${WRKSRC}/kBuild/sdks/LIBSDL.kmk \
	    ${WRKSRC}/src/VBox/Additions/x11/Installer/vboxclient.desktop \
	    ${WRKSRC}/src/VBox/Additions/x11/vboxmouse/Makefile.kmk \
	    ${WRKSRC}/src/VBox/Additions/x11/vboxvideo/Makefile.kmk
	@${REINPLACE_CMD} -e 's|/usr/bin/VBoxClient|${PREFIX}/bin/VBoxClient|' \
	    ${WRKSRC}/src/VBox/Additions/x11/Installer/98vboxadd-xclient
	@${REINPLACE_CMD} \
	    -e 's|\$$KBUILDDIR_BIN/kmk_sed|${LOCALBASE}/bin/kmk_sed|g' \
	    ${WRKSRC}/configure
	# Always use the iconv in libc; see emulators/virtualbox-ose.
	@${REINPLACE_CMD} -e 's|iconv||' ${WRKSRC}/Config.kmk \
	    ${WRKSRC}/src/VBox/Runtime/Makefile.kmk \
	    ${WRKSRC}/src/VBox/Additions/x11/VBoxClient/Makefile.kmk
	@${ECHO_CMD} 'VBOX_ICONV_DEFS = LIBICONV_PLUG' >> ${WRKSRC}/LocalConfig.kmk

post-patch-X11-on:
	@${ECHO_CMD} 'VBOX_USE_SYSTEM_XORG_HEADERS = 1' >> \
	    ${WRKSRC}/LocalConfig.kmk

pre-build:
	cd ${WRKSRC} && ${SH} -c \
	    ". env.sh && ${KMK_CONFIG} ${LOCALBASE}/bin/kmk"

do-install:
	${MKDIR} ${KMODDIR}
	${INSTALL_KLD} ${VBOX_BIN}/src/vboxguest/vboxguest.ko \
	    ${KMODDIR}
	${INSTALL_KLD} ${VBOX_BIN}/vboxvfs.ko ${KMODDIR}
	${INSTALL_LIB} ${VBOX_BIN}/pam_vbox.so ${PREFIX}/lib
	${INSTALL_PROGRAM} ${VBOX_SBINS:S|^|${VBOX_BIN}/|} \
	    ${PREFIX}/sbin/

do-install-X11-on:
	${INSTALL_PROGRAM} ${VBOX_BIN}/VBoxClient ${FAKE_DESTDIR}${PREFIX}/bin/
	${INSTALL_SCRIPT} \
	    ${WRKSRC}/src/VBox/Additions/x11/Installer/98vboxadd-xclient \
	    ${FAKE_DESTDIR}${PREFIX}/bin/VBoxClient-all
	# X11 autostart
	${MKDIR} ${FAKE_DESTDIR}${PREFIX}/etc/xdg/autostart/
	${INSTALL_DATA} \
	    ${WRKSRC}/src/VBox/Additions/x11/Installer/vboxclient.desktop \
	    ${FAKE_DESTDIR}${PREFIX}/etc/xdg/autostart/
	# KDE autostart
	${MKDIR} ${FAKE_DESTDIR}${PREFIX}/share/autostart/
	${INSTALL_DATA} \
	    ${WRKSRC}/src/VBox/Additions/x11/Installer/vboxclient.desktop \
	    ${FAKE_DESTDIR}${PREFIX}/share/autostart/
	${MKDIR} ${FAKE_DESTDIR}${VIDEODIR}
	${INSTALL_LIB} ${VBOX_BIN}/vboxvideo_drv_system.so \
	    ${FAKE_DESTDIR}${VIDEODIR}/vboxvideo_drv.so
	${MKDIR} ${FAKE_DESTDIR}${INPUTDIR}
	${INSTALL_LIB} ${VBOX_BIN}/vboxmouse_drv_system.so \
	    ${FAKE_DESTDIR}${INPUTDIR}/vboxmouse_drv.so

.include <bsd.port.post.mk>
