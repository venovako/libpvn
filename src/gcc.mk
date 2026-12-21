ARFLAGS=rsv
CC=$(COMPILER_PREFIX)gcc$(COMPILER_SUFFIX)
CXX=$(COMPILER_PREFIX)g++$(COMPILER_SUFFIX)
FC=$(COMPILER_PREFIX)gfortran$(COMPILER_SUFFIX)
ifndef GCC
GCC=$(CC)
endif # !GCC
FCFLAGS=-cpp -ffree-line-length-none
ifdef NDEBUG
PFLAGS=-DNDEBUG=$(NDEBUG)
CFLAGS=-O$(NDEBUG) -fno-math-errno
CXXFLAGS=-O$(NDEBUG) -fno-math-errno
FCFLAGS += -O$(NDEBUG) -fno-math-errno
else # DEBUG
PFLAGS=-DPVN_DEBUG=STDERR_FILENO
CFLAGS=-Og -ggdb3
CXXFLAGS=-Og -ggdb3
FCFLAGS += -Og -ggdb3 -finit-local-zero -finit-derived -fcheck=all
endif # ?NDEBUG
ifeq ($(OS),Linux)
PFLAGS += -D_GNU_SOURCE -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64 -D_TIME_BITS=64
endif # Linux
#PFLAGS += -DPIC
CFLAGS += -std=gnu$(shell if [ `$(CC) -dumpversion | cut -f1 -d.` -ge 15 ]; then echo 2y; else echo 2x; fi) -fPIC -pthread -fvect-cost-model=unlimited
CXXFLAGS += -std=gnu++2c -fPIC -pthread -fvect-cost-model=unlimited
FCFLAGS += -fPIC -pthread -fvect-cost-model=unlimited -frecursive -fstack-arrays
ifdef STRICT
PFLAGS += -DPVN_STRICT=$(STRICT)
CFLAGS += -frounding-math -fsignaling-nans
CXXFLAGS += -frounding-math -fsignaling-nans
FCFLAGS += -frounding-math -fsignaling-nans
ifeq ($(STRICT),0)
CFLAGS += -ffp-contract=fast
CXXFLAGS += -ffp-contract=fast
FCFLAGS += -ffp-contract=fast
else # STRICT != 0
CFLAGS += -ffp-contract=on
CXXFLAGS += -ffp-contract=on
FCFLAGS += -ffp-contract=on
endif # ?STRICT
else # !STRICT
CFLAGS += -ffp-contract=fast
CXXFLAGS += -ffp-contract=fast
FCFLAGS += -ffp-contract=fast
endif # ?STRICT
FCFLAGS += -fprotect-parens $(shell if [ `$(CC) -dumpversion | cut -f1 -d.` -ge 16 ]; then echo -fcx-method=stdc -funsigned; fi)
ifndef VECLEN
CFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
CXXFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
FCFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
endif # !VECLEN
ifdef OPENMP
PFLAGS += -DPVN_OPENMP=$(OPENMP)
CFLAGS += -fopenmp
CXXFLAGS += -fopenmp
FCFLAGS += -fopenmp
else # !OPENMP
CFLAGS += -fopenmp-simd
CXXFLAGS += -fopenmp-simd
FCFLAGS += -fopenmp-simd
endif # ?OPENMP
ifndef NATIVE
NATIVE=native
endif # !NATIVE
ifndef MARCH
MARCH=$(NATIVE)
endif # !MARCH
ifeq ($(ARCH),ppc64le)
CFLAGS += -mcpu=$(MARCH) -mtraceback=full
CXXFLAGS += -mcpu=$(MARCH) -mtraceback=full
FCFLAGS += -mcpu=$(MARCH) -mtraceback=full
NATIVE_MARCH=-mcpu=$(NATIVE)
else # !ppc64le
CFLAGS += -march=$(MARCH)
CXXFLAGS += -march=$(MARCH)
FCFLAGS += -march=$(MARCH)
NATIVE_MARCH=-march=$(NATIVE)
endif # ?ppc64le
CFLAGS += -Wall -Wextra -Wno-deprecated -Wno-frame-address -Wno-stringop-truncation
CXXFLAGS += -Wall -Wextra -Wno-deprecated -Wno-stringop-truncation
FCFLAGS += -Wno-deprecated
ifdef SLEEF
ifneq ($(sleef),0)
CFLAGS += -Wno-unknown-pragmas -Wno-unused-function -Wno-unused-parameter
CXXFLAGS += -Wno-unknown-pragmas -Wno-unused-function -Wno-unused-parameter
endif # ?sleef
endif # SLEEF
ifeq ($(findstring MINGW64,$(OS)),MINGW64)
PFLAGS += -DPVN_EXTERN_C=EXTERN_C -DPVN_MINGW64=UCRT64
endif # ?MINGW64
