# Release version
m4_define([package_version_major], [1])
m4_define([package_version_minor], [10])
m4_define([package_version_micro], [0])

# API version
m4_define([api_version], [package_version_major])

AC_PREREQ([2.69])
LT_PREREQ([2.4.6]) # not sure if this version is really needed
AC_INIT([xlibs],
        [package_version_major.package_version_minor.package_version_micro],
        [astrobit2@yahoo.com],
        [xlibs],
        [https://github.com/astrobit/xlibs])
AC_CONFIG_SRCDIR([xstdlib/include/xstdlib.h])
AC_CONFIG_MACRO_DIRS([m4])

AM_INIT_AUTOMAKE([foreign subdir-objects])

# Compilers and language
AC_PROG_CXX
AC_LANG([C++])
AX_CXX_COMPILE_STDCXX([20], [noext], [mandatory]) # C++20 is required
AC_OPENMP # xmath requires OpenMP

# Build tools
LT_INIT
AC_PROG_MKDIR_P
PKG_PROG_PKG_CONFIG
PKG_INSTALLDIR

# MPI is optional, for xio
AX_MPI([have_mpi=yes], [have_mpi=no])
AM_CONDITIONAL([HAVE_MPI], [test "x$have_mpi" = xyes])

# HDF5 is required by xflash
AC_CHECK_HEADERS([hdf5.h], [],
  [AC_MSG_ERROR([hdf5.h not found. Install the HDF5 development package (hdf5-devel on Fedora), or set CPPFLAGS to its location.])])
AC_CHECK_LIB([hdf5], [H5open], [:],
  [AC_MSG_ERROR([libhdf5 not found. Install the HDF5 development package (hdf5-devel on Fedora), or set LDFLAGS to its location.])])

# TODO - need to add other header file checks

AC_SUBST([PACKAGE_VERSION_MAJOR], [package_version_major])
AC_SUBST([PACKAGE_VERSION_MINOR], [package_version_minor])
AC_SUBST([PACKAGE_VERSION_MICRO], [package_version_micro])
AC_SUBST([API_VERSION], [api_version])

AC_CONFIG_FILES([
  Makefile
  testing/Makefile
  xastro/Makefile
  xcpp/Makefile
  xflash/Makefile
  xio/Makefile
  xmath/Makefile
  xstdlib/Makefile
  xtime/Makefile
  xtools/Makefile
])

# pkg-config files, named with the API version
AC_CONFIG_FILES([
  xastro/xastro-$API_VERSION.pc:xastro/xastro.pc.in
  xcpp/xcpp-$API_VERSION.pc:xcpp/xcpp.pc.in
  xflash/xflash-$API_VERSION.pc:xflash/xflash.pc.in
  xio/xio-$API_VERSION.pc:xio/xio.pc.in
  xio/xio_mpi-$API_VERSION.pc:xio/xio_mpi.pc.in
  xmath/xmath-$API_VERSION.pc:xmath/xmath.pc.in
  xstdlib/xstdlib-$API_VERSION.pc:xstdlib/xstdlib.pc.in
  xtime/xtime-$API_VERSION.pc:xtime/xtime.pc.in
], [], [API_VERSION='$API_VERSION'])

AC_OUTPUT
