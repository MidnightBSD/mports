PORTNAME=	vulkan-memory-allocator
DISTVERSIONPREFIX=	v
DISTVERSION=	3.5.0
CATEGORIES=	graphics

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Easy to integrate Vulkan memory allocation library
WWW=		https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator

LICENSE=	mit
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	vulkan-headers>0:graphics/vulkan-headers

USES=		cmake
USE_GITHUB=	yes
GH_ACCOUNT=	GPUOpen-LibrariesAndSDKs
GH_PROJECT=	VulkanMemoryAllocator

CMAKE_ON=	VMA_ENABLE_INSTALL
CMAKE_OFF=	VMA_BUILD_DOCUMENTATION VMA_BUILD_SAMPLES

NO_ARCH=	yes
NO_TEST=	yes
STRIP=		# nothing to strip

PLIST_FILES=	include/vk_mem_alloc.h \
		share/cmake/VulkanMemoryAllocator/VulkanMemoryAllocatorConfig.cmake \
		share/cmake/VulkanMemoryAllocator/VulkanMemoryAllocatorConfigVersion.cmake

.include <bsd.port.mk>
