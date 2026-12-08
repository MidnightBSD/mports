PORTNAME=	units
DISTVERSION=	0.8-7
CATEGORIES=	math
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	ports@MidnightBSD.org
COMMENT=	Measurement Units for R Vectors
WWW=		https://cran.r-project.org/package=units

LICENSE=	gpl2

CRAN_DEPENDS=	R-cran-Rcpp>=0.12.10:devel/R-cran-Rcpp
BUILD_DEPENDS=	${CRAN_DEPENDS}
LIB_DEPENDS=	libexpat.so:textproc/expat2 \
		libudunits2.so:science/udunits
RUN_DEPENDS=	${CRAN_DEPENDS}
TEST_DEPENDS=	R-cran-knitr>0:print/R-cran-knitr \
		R-cran-testthat>0:devel/R-cran-testthat

USES=		cran:auto-plist,compiles

TESTING_UNSAFE=	https://github.com/r-quantities/units/issues/354

post-patch:
	${REINPLACE_CMD} 's/PKG_LIBS = @LIBS@/PKG_LIBS = @LIBS@ -lexecinfo/' \
		${WRKSRC}/src/Makevars.in

.include <bsd.port.mk>
