OS=$(shell uname)

ifdef STATIC
ifeq ($(OS),Darwin)
$(error static linking is not supported on Darwin) #override undefine STATIC
endif # Darwin
else # !STATIC
ifeq ($(findstring MINGW64,$(OS)),MINGW64)
STATIC=-s
endif # MINGW64
endif # ?STATIC

MACHINE=$(shell uname -m)
ifeq ($(MACHINE),amd64)
ARCH=x86_64
else # !amd64
ifeq ($(MACHINE),arm64)
ARCH=aarch64
else # !arm64
ARCH=$(MACHINE)
endif # ?arm64
endif # ?amd64

ifeq ($(OS),Darwin)
DYNAMIC=dylib
else # !Darwin
DYNAMIC=so
endif # ?Darwin
RM=rm -rfv

ifndef COMPILER
ifeq ($(OS),Linux)
COMPILER=gcc
else # !Linux
COMPILER=clang
endif # ?Linux
endif # !COMPILER

ifneq ($(COMPILER),gcc)
ifndef GCC
ifeq ($(OS),Darwin)
ifndef GNU
GNU=-16
endif # !GNU
endif # Darwin
GCC=gcc$(GNU)
endif # !GCC
endif # !gcc

include $(COMPILER).mk
MKFS=GNUmakefile $(COMPILER).mk

ifeq ($(findstring 86,$(ARCH)),86)
ifneq ($(COMPILER),clang)
ifneq ($(COMPILER),nvc)
ifneq ($(COMPILER),aoc)
ifndef QUADMATH
QMD=$(realpath $(shell $(GCC) -print-file-name=libquadmath.$(DYNAMIC)))
ifeq ($(QMD),)
QMA=$(realpath $(shell $(GCC) -print-file-name=libquadmath.a))
ifneq ($(QMA),)
QUADMATH=$(QMA)
endif # QMA
else # QMD
QUADMATH=$(QMD)
endif # ?QMD
endif # !QUADMATH
endif # !aoc
endif # !nvc
endif # !clang
endif # ?86

INCS=-I$(CURDIR)

SRCS=pvn.c \
pvn_aux.c \
pvn_bio.c \
pvn_bmp.c \
pvn_cjs.c \
pvn_cma.c \
pvn_crm.c \
pvn_det.c \
pvn_djs.c \
pvn_err.c \
pvn_ev2.c \
pvn_fmt.c \
pvn_jv2.c \
pvn_lds.c \
pvn_mem.c \
pvn_mm2.c \
pvn_nrm.c \
pvn_plt.c \
pvn_ran.c \
pvn_sv2.c \
pvn_tar.c \
pvn_vec.c \
pvn_vis.c \
pvn_lock.c \
pvn_timer.c
ifneq ($(findstring MINGW64,$(OS)),MINGW64)
SRCS += pvn_prof.c
endif # !MINGW64
ifeq ($(findstring mpi,$(COMPILER_PREFIX)),mpi)
PFLAGS += -DPVN_MPI=50 -DPVN_MPI_ABI=10
CFLAGS += -mpi-abi
CXXFLAGS += -mpi-abi
FCFLAGS += -mt_mpi
SRCS += pvn_mpi.c
endif # MPI

ifdef SLEEF
ifndef sleef
sleef=1
endif # !sleef
INCS += -I$(SLEEF)/../include
PFLAGS += -DPVN_SLEEF=$(sleef)
endif # SLEEF
ifdef MPC
SRCS += pvn_mpc.c
INCS += -I$(MPC)/../include
PFLAGS += -DPVN_MPC=1
endif # MPC
ifdef MPFR
SRCS += pvn_mpfr.c
INCS += -I$(MPFR)/../include
PFLAGS += -DPVN_MPFR=1
endif # MPFR
ifdef GMP
SRCS += pvn_gmp.c
INCS += -I$(GMP)/../include
PFLAGS += -DPVN_GMP=1
endif # GMP

ifdef SAFE
ifeq ($(findstring NRM,$(SAFE)),NRM)
PFLAGS += -DPVN_NRM_SAFE=15
endif # NRM
ifeq ($(findstring nRM,$(SAFE)),nRM)
PFLAGS += -DPVN_NRM_SAFE=13
endif # nRM
ifeq ($(findstring NrM,$(SAFE)),NrM)
PFLAGS += -DPVN_NRM_SAFE=11
endif # NrM
ifeq ($(findstring nrM,$(SAFE)),nrM)
PFLAGS += -DPVN_NRM_SAFE=9
endif # nrM
ifeq ($(findstring NRm,$(SAFE)),NRm)
PFLAGS += -DPVN_NRM_SAFE=7
endif # NRm
ifeq ($(findstring nRm,$(SAFE)),nRm)
PFLAGS += -DPVN_NRM_SAFE=5
endif # nRm
ifeq ($(findstring Nrm,$(SAFE)),Nrm)
PFLAGS += -DPVN_NRM_SAFE=3
endif # Nrm
ifeq ($(findstring nrm,$(SAFE)),nrm)
PFLAGS += -DPVN_NRM_SAFE=1
endif # nrm
ifeq ($(findstring SV2,$(SAFE)),SV2)
PFLAGS += -DPVN_SV2_SAFE=7
endif # SV2
ifeq ($(findstring sV2,$(SAFE)),sV2)
PFLAGS += -DPVN_SV2_SAFE=5
endif # sV2
ifeq ($(findstring Sv2,$(SAFE)),Sv2)
PFLAGS += -DPVN_SV2_SAFE=3
endif # Sv2
ifeq ($(findstring sv2,$(SAFE)),sv2)
PFLAGS += -DPVN_SV2_SAFE=1
endif # sv2
endif # SAFE

ifdef VECLEN
PFLAGS += -DPVN_VECLEN=$(VECLEN)
endif # VECLEN

CR_SRCS= \
../inc/hypotf_noerrno.c \
../inc/powf_noerrno.c \
../inc/rsqrtf_noerrno.c \
../inc/sincosf_noerrno.c \
../inc/hypot_noerrno.c \
../inc/pow_noerrno.c \
../inc/rsqrt_noerrno.c \
../inc/sincos_noerrno.c
ifdef QUADMATH
CR_SRCS += \
../inc/hypotq_noerrno.c \
../inc/rsqrtq_noerrno.c \
../inc/sqrtq_noerrno.c
else # !QUADMATH
ifeq ($(COMPILER),gcc)
CR_SRCS += \
../inc/hypotq_portable.c \
../inc/rsqrtq_portable.c \
../inc/sqrtq_portable.c
endif # gcc
endif # ?QUADMATH
ifeq ($(findstring 86,$(ARCH)),86)
ifneq ($(findstring MINGW64,$(OS)),MINGW64)
CR_SRCS += \
../inc/hypotl_noerrno.c \
../inc/powl_noerrno.c \
../inc/rsqrtl_noerrno.c
ifdef QUADMATH
PFLAGS += -DPVN_CR_MATH=15
else # !QUADMATH
PFLAGS += -DPVN_CR_MATH=11
endif # ?QUADMATH
else # MINGW64
ifdef QUADMATH
PFLAGS += -DPVN_CR_MATH=7
else # !QUADMATH
PFLAGS += -DPVN_CR_MATH=3
endif # ?QUADMATH
endif # ?MINGW64
else # !86
ifeq ($(COMPILER),gcc)
PFLAGS += -DPVN_CR_MATH=7
else # !gcc
PFLAGS += -DPVN_CR_MATH=3
endif # ?gcc
endif # ?86
ifndef NDEBUG
PFLAGS += -DCORE_MATH_SUPPORT_ERRNO
endif # !NDEBUG
CR_OBJS=$(CR_SRCS:.c=.o)

ifdef OPENMP
ifdef PROFILE
ifeq ($(PROFILE),0)
override PROFILE=1
endif # ?PROFILE
endif # PROFILE
endif # OPENMP

ifdef PROFILE
ifeq ($(COMPILER),nvc)
# the following output is produced with nvc 26.11ng-beta-0:
# inlinable function call in a function with debug info must have a !dbg location
#   call void @__cyg_profile_func_enter(ptr %prof.thisfn, ptr %prof.callsite)
# see also https://github.com/llvm/llvm-project/issues/58770
$(error profiling is not supported with nvc) #override undefine PROFILE
#CFLAGS += -Minstrument
#CXXFLAGS += -Minstrument
#FCFLAGS += -Minstrument
else # !nvc
PFLAGS += -DPVN_PROFILE=$(PROFILE)u
CFLAGS += -fno-inline -finstrument-functions
CXXFLAGS += -fno-inline -finstrument-functions
FCFLAGS += -fno-inline -finstrument-functions
endif # ?nvc
endif # PROFILE

ifdef PRINTOUT
PFLAGS += -DPVN_PRINTOUT=STD$(PRINTOUT)_FILENO
endif # PRINTOUT

ifdef QUADMATH
ifeq ($(COMPILER),gcc)
PFLAGS += -DPVN_QUADMATH=1
else # !gcc
PFLAGS += -DPVN_QUADMATH=2
endif # ?gcc
endif # QUADMATH

ifneq ($(OS),Linux)
ifdef SORT
PFLAGS += -DPVN_SORT=$(SORT)
endif # SORT
endif # !Linux

HDRS=$(SRCS:.c=.h)
OBJS=$(SRCS:.c=.o) $(CR_OBJS)
EXES=$(SRCS:.c=.exe) ../etc/gen_cbar.exe ../etc/test_vis.exe
LIBS=libpvn.a
ifneq ($(findstring MINGW64,$(OS)),MINGW64)
LIBS += libpvn.$(DYNAMIC)
endif # !MINGW64

ifeq ($(OS),Darwin)
PFLAGS += -DPVN_DYNAMIC=2
DLDFLAGS=-dynamiclib -Wl,-install_name,$(CURDIR)/libpvn.$(DYNAMIC) -Wl,-warn_unused_dylibs -Wl,-warn_commons -Wl,-bind_at_load -Wl,-root_safe -Wl,-setuid_safe
LDFLAGS=-rdynamic -Wl,-warn_unused_dylibs -Wl,-warn_commons -Wl,-bind_at_load
else # !Darwin
ifndef STATIC
PFLAGS += -DPVN_DYNAMIC=1
endif # !STATIC
DLDFLAGS=-shared -Wl,--sort-common -Wl,--warn-common
ifdef NDEBUG
ifneq ($(NDEBUG),g)
DLDFLAGS += -Wl,-O$(NDEBUG)
endif # !g
endif # NDEBUG
DLDFLAGS += -Wl,-z,global -Wl,-z,now
ifeq ($(COMPILER),nvc)
LDFLAGS=-Wl,-E
else # !nvc
ifeq ($(findstring MINGW64,$(OS)),MINGW64)
LDFLAGS=-Wl,--major-os-version=10
else # !MINGW64
LDFLAGS=-rdynamic
endif # ?MINGW64
endif # ?nvc
ifdef STATIC
LDFLAGS += -static -Wl,$(STATIC)
else # !STATIC
LDFLAGS += -Wl,-z,now
endif # ?STATIC
LDFLAGS += -Wl,--sort-common -Wl,--warn-common
endif # ?Darwin
LNK=
ifdef SLEEF
LNK += -L$(SLEEF)
ifeq ($(OS),Darwin)
LNK += -Wl,-rpath,$(SLEEF)
else # !Darwin
ifndef STATIC
LNK += -Wl,-rpath=$(SLEEF)
endif # !STATIC
endif # ?Darwin
ifeq ($(sleef),0)
LNK += -lsleefquad
endif # ?sleef
LNK += -lsleef -ltlfloat
endif # SLEEF
ifdef MPC
LNK += -L$(MPC)
ifeq ($(OS),Darwin)
LNK += -Wl,-rpath,$(MPC)
else # !Darwin
ifndef STATIC
LNK += -Wl,-rpath=$(MPC)
endif # !STATIC
endif # ?Darwin
LNK += -lmpc
endif # MPC
ifdef MPFR
LNK += -L$(MPFR)
ifeq ($(OS),Darwin)
LNK += -Wl,-rpath,$(MPFR)
else # !Darwin
ifndef STATIC
LNK += -Wl,-rpath=$(MPFR)
endif # !STATIC
endif # ?Darwin
LNK += -lmpfr
endif # MPFR
ifdef GMP
LNK += -L$(GMP)
ifeq ($(OS),Darwin)
LNK += -Wl,-rpath,$(GMP)
else # !Darwin
ifndef STATIC
LNK += -Wl,-rpath=$(GMP)
endif # !STATIC
endif # ?Darwin
LNK += -lgmp
endif # GMP
ifdef QUADMATH
ifdef QMA
LNK += $(QUADMATH)
else # !QMA
ifdef QMD
QMP=$(dir $(QUADMATH))
LNK += -L$(QMP)
ifeq ($(OS),Darwin)
LNK += -Wl,-rpath,$(QMP)
else # !Darwin
ifndef STATIC
LNK += -Wl,-rpath=$(QMP)
endif # !STATIC
endif # ?Darwin
LNK += -lquadmath
else # !QMD
LNK += $(QUADMATH)
endif # ?QMD
endif # ?QMA
endif # QUADMATH
ifeq ($(OS),Darwin)
ifdef OPENMP
ifeq ($(COMPILER),clang)
LOMP=omp
else # gcc
LOMP=gomp
endif # ?COMPILER
DOMP=$(dir $(realpath $(shell $(CC) -print-file-name=lib$(LOMP).dylib)))
LNK += -L$(DOMP) -Wl,-rpath,$(DOMP) -l$(LOMP)
endif # OPENMP
LGCC=$(dir $(realpath $(shell $(GCC) -print-file-name=libgcc_s.1.1.dylib)))
LNK += -L$(LGCC) -Wl,-rpath,$(LGCC) -lgcc_s.1.1
else # !Darwin
ifdef STATIC
LNK += -static-libgcc
else # !STATIC
ifeq ($(findstring BSD,$(OS)),BSD)
ifeq ($(COMPILER),gcc)
LNK += -Wl,-rpath=/usr/local/lib/gcc$(shell $(CC) -dumpversion | cut -f1 -d.)
endif # gcc
endif # BSD
LNK += -lgcc_s
endif # ?STATIC
endif # ?Darwin
ifeq ($(findstring BSD,$(OS)),BSD)
LNK += -lexecinfo -lelf
endif # BSD
LNK += -lpthread -lm
ifneq ($(findstring MINGW64,$(OS)),MINGW64)
LNK += -ldl
endif # !MINGW64
LNK += -lc
LNKX=-L$(CURDIR)
ifeq ($(OS),Darwin)
LNKX += -Wl,-rpath,$(CURDIR)
else # !Darwin
ifndef STATIC
LNKX += -Wl,-rpath=$(CURDIR)
endif # !STATIC
endif # ?Darwin
LNKX += -lpvn $(subst / , ,$(LNK))

PFLAGS += $(subst / , ,$(INCS))
AFLAGS := -DPVN_CC="\"$(CC)\"" -DPVN_CXX="\"$(CXX)\"" -DPVN_FC="\"$(FC)\"" -DPVN_CPPFLAGS="\"$(PFLAGS)\"" -DPVN_CFLAGS="\"$(CFLAGS)\"" -DPVN_CXXFLAGS="\"$(CXXFLAGS)\"" -DPVN_FCFLAGS="\"$(FCFLAGS)\"" -DPVN_LDFLAGS="\"$(LDFLAGS)\"" -DPVN_LIBS="\"$(LNKX)\""

CCFLAGS=$(CFLAGS) $(PFLAGS)
CLFLAGS=$(subst PIC,PIE,$(CCFLAGS))
CXFLAGS=$(subst PIC,PIE,$(CXXFLAGS)) $(PFLAGS)
FLFLAGS=$(subst PIC,PIE,$(FCFLAGS)) $(PFLAGS)

.PHONY: all ex help clean

all: $(LIBS) $(EXES)
	./pvn.exe > pvn.mk
	@echo "BUILT: $(LIBS) $(EXES)"

ex: all ../var/ex_cpp.exe ../var/ex_ftn.exe
	../var/ex_cpp.exe
	../var/ex_ftn.exe

help:
ifeq ($(OS),Linux)
	@echo $(MAKE) "[COMPILER=gcc|clang|icx|nvc|aoc] [COMPILER_PREFIX=...] [COMPILER_SUFFIX=...] [NATIVE=...] [MARCH=...] [NDEBUG=0|1|2|3|...] [STRICT=0|1] [PRINTOUT=OUT|ERR] [VECLEN=...] [OPENMP=...] [PROFILE=...] [SAFE=...] [QUADMATH=...] [GMP=...] [MPFR=...] [MPC=...] [SLEEF=... [sleef=1|0|2]] [STATIC=-S|-s] [all|ex|clean|help]"
else # !Linux
ifeq ($(OS),Darwin)
	@echo $(MAKE) "[COMPILER=clang|gcc] [COMPILER_PREFIX=...] [COMPILER_SUFFIX=...] [NATIVE=...] [MARCH=...] [NDEBUG=0|1|2|3|...] [STRICT=0|1] [PRINTOUT=OUT|ERR] [VECLEN=...] [OPENMP=...] [PROFILE=...] [SAFE=...] [SORT=qsort|psort|heapsort|mergesort] [QUADMATH=...] [GMP=...] [MPFR=...] [MPC=...] [SLEEF=... [sleef=1|0|2]] [all|ex|clean|help]"
else # !Darwin
	@echo $(MAKE) "[COMPILER=clang|gcc] [COMPILER_PREFIX=...] [COMPILER_SUFFIX=...] [NATIVE=...] [MARCH=...] [NDEBUG=0|1|2|3|...] [STRICT=0|1] [PRINTOUT=OUT|ERR] [VECLEN=...] [OPENMP=...] [PROFILE=...] [SAFE=...] [SORT=qsort|heapsort|mergesort] [QUADMATH=...] [GMP=...] [MPFR=...] [MPC=...] [SLEEF=... [sleef=1|0|2]] [STATIC=-S|-s] [all|ex|clean|help]"
endif # ?Darwin
endif # ?Linux

libpvn.a: $(OBJS) $(MKFS)
	$(AR) $(ARFLAGS) $@ $(OBJS)

ifeq ($(OS),Darwin)
libpvn.dylib: libpvn.a $(MKFS)
	$(CC) $(DLDFLAGS) -o $@ $(OBJS) $(LNK)
else # !Darwin
# Everything works fine when creating libpvn.so with ld on Linux+glibc,
# until the PROFILE macro is set, and so atexit(3) becomes required in
# pvn_prof.c.  This thread explains the "undefined reference to atexit"
# error and why a shared library should NOT be created with ld:
# https://sourceware.org/pipermail/libc-alpha/2001-May/006538.html
libpvn.so: libpvn.a $(MKFS)
	$(CC) $(DLDFLAGS) -o $@ $(OBJS)
endif # ?Darwin

%.o : %.c $(HDRS) $(MKFS)
	$(CC) $(CCFLAGS) -c $< -o $@

ifdef STATIC
%.exe : %.c $(HDRS) libpvn.a $(MKFS)
	$(CC) $(CLFLAGS) -DPVN_TEST=2 $< -o $@ $(LDFLAGS) $(LNKX)

pvn.exe: pvn.c $(HDRS) libpvn.a $(MKFS)
	$(CC) $(CLFLAGS) -DPVN_TEST=2 $(NATIVE_MARCH) $(AFLAGS) $< -o $@ $(LDFLAGS) $(LNKX)
else # !STATIC
%.exe : %.c $(HDRS) libpvn.$(DYNAMIC) $(MKFS)
	$(CC) $(CLFLAGS) -DPVN_TEST=1 $< -o $@ $(LDFLAGS) $(LNKX)

pvn.exe: pvn.c $(HDRS) libpvn.$(DYNAMIC) $(MKFS)
	$(CC) $(CLFLAGS) -DPVN_TEST=1 $(NATIVE_MARCH) $(AFLAGS) $< -o $@ $(LDFLAGS) $(LNKX)
endif # ?STATIC

../etc/gen_cbar.exe: ../etc/gen_cbar.c $(LIBS) $(MKFS)
	$(CC) $(CLFLAGS) $< -o $@ $(LDFLAGS) $(LNKX)

../etc/test_vis.exe: ../etc/test_vis.c $(LIBS) $(MKFS)
	$(CC) $(CLFLAGS) $< -o $@ $(LDFLAGS) $(LNKX)

../var/ex_cpp.exe: ../var/ex_cpp.cpp $(LIBS) $(MKFS)
	$(CXX) $(CXFLAGS) $< -o $@ $(LDFLAGS) $(LNKX)

../var/ex_ftn.exe: ../var/ex_ftn.F90 $(LIBS) $(MKFS)
	$(FC) $(FLFLAGS) $< -o $@ $(LDFLAGS) $(LNKX)

clean:
	-$(RM) pvn*.exe
	-$(RM) ../etc/*.exe
	-$(RM) ../var/*.exe
	-$(RM) libpvn.so
	-$(RM) libpvn.dylib
	-$(RM) libpvn.a
	-$(RM) *.o
	-$(RM) *.optrpt
	-$(RM) ../inc/*.o
	-$(RM) ../inc/*.optrpt
	-$(RM) *.dSYM
	-$(RM) pvn.mk
