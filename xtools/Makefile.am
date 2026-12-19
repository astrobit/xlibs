AUTOMAKE_OPTIONS = foreign subdir-objects
bin_PROGRAMS = xdatasettocsv xdatasetget xgenwiki textcol xexpfit xlinfit xpolyfit xpolyfit-xt

AM_CPPFLAGS = -I${srcdir}/include

xdatasettocsv_SOURCES = src/xdatasettocsv.cpp
xdatasettocsv_LDADD = ${top_srcdir}/xio/libxio.la ${top_srcdir}/xstdlib/libxstdlib.la
xdatasettocsv_CPPFLAGS = -I${top_srcdir}/xio/include -I${top_srcdir}/xstdlib/include

xdatasetget_SOURCES = src/xdatasetget.cpp
xdatasetget_LDADD = ${top_srcdir}/xio/libxio.la ${top_srcdir}/xstdlib/libxstdlib.la
xdatasetget_CPPFLAGS = -I${top_srcdir}/xio/include -I${top_srcdir}/xstdlib/include

xgenwiki_SOURCES = src/xgenwiki.cpp
xgenwiki_LDADD = ${top_srcdir}/xcpp/libxcpp.la
xgenwiki_CPPFLAGS = -I${top_srcdir}/xcpp/include

textcol_SOURCES = src/textcolumize.cpp

xexpfit_SOURCES = src/expfit.cpp
xexpfit_LDADD = ${top_srcdir}/xmath/libxmath.la ${top_srcdir}/xio/libxio.la ${top_srcdir}/xstdlib/libxstdlib.la
xexpfit_CPPFLAGS = -I${srcdir}/include -I${top_srcdir}/xmath/include -I${top_srcdir}/xio/include -I${top_srcdir}/xstdlib/include $(OPENMP_CXXFLAGS)

xlinfit_SOURCES = src/linfit.cpp
xlinfit_LDADD = ${top_srcdir}/xmath/libxmath.la ${top_srcdir}/xio/libxio.la ${top_srcdir}/xstdlib/libxstdlib.la
xlinfit_CPPFLAGS = -I${srcdir}/include -I${top_srcdir}/xmath/include -I${top_srcdir}/xio/include -I${top_srcdir}/xstdlib/include $(OPENMP_CXXFLAGS)

xpolyfit_SOURCES = src/polyfit.cpp
xpolyfit_LDADD = ${top_srcdir}/xmath/libxmath.la ${top_srcdir}/xio/libxio.la ${top_srcdir}/xstdlib/libxstdlib.la
xpolyfit_CPPFLAGS = -I${srcdir}/include -I${top_srcdir}/xmath/include -I${top_srcdir}/xio/include -I${top_srcdir}/xstdlib/include $(OPENMP_CXXFLAGS)

xpolyfit_xt_SOURCES = src/polyfit-xtensor.cpp
xpolyfit_xt_LDADD = ${top_srcdir}/xio/libxio.la ${top_srcdir}/xstdlib/libxstdlib.la
xpolyfit_xt_CPPFLAGS = -I${top_srcdir}/xio/include -I${top_srcdir}/xstdlib/include -DXTENSOR_USE_OPENMP=ON -DXTENSOR_ENABLE_ASSERT=ON -std=c++23

