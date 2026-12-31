ARFLAGS=rsv
CC=$(COMPILER_PREFIX)clang$(COMPILER_SUFFIX)
CXX=$(COMPILER_PREFIX)clang++$(COMPILER_SUFFIX)
FC=$(COMPILER_PREFIX)flang$(COMPILER_SUFFIX)
ifdef NDEBUG
PFLAGS=-DNDEBUG=$(NDEBUG)
CFLAGS=-O$(NDEBUG) -fno-math-errno -fvectorize -fslp-vectorize
CXXFLAGS=-O$(NDEBUG) -fno-math-errno -fvectorize -fslp-vectorize
FCFLAGS=-cpp -O$(NDEBUG) -fvectorize -fslp-vectorize
else # DEBUG
PFLAGS=-DPVN_DEBUG=STDERR_FILENO
CFLAGS=-Og -g
CXXFLAGS=-Og -g
FCFLAGS=-cpp -O0 -g
endif # ?NDEBUG
ifeq ($(OS),Linux)
PFLAGS += -D_GNU_SOURCE -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64 -D_TIME_BITS=64
endif # Linux
#PFLAGS += -DPIC
CFLAGS += -std=gnu$(shell if [ `$(CC) -dumpversion | cut -f1 -d.` -ge 19 ]; then echo 2y; else echo 18; fi) -fPIC -pthread
CXXFLAGS += -std=gnu++$(shell if [ `$(CC) -dumpversion | cut -f1 -d.` -ge 19 ]; then echo 2c; else echo 2b; fi) -fPIC -pthread
FCFLAGS += -fPIC -pthread -fimplicit-none -fstack-arrays
ifdef STRICT
PFLAGS += -DPVN_STRICT=$(STRICT)
CFLAGS += -ffp-model=strict
CXXFLAGS += -ffp-model=strict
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
CFLAGS += -ffp-model=precise -ffp-contract=fast -fno-math-errno
CXXFLAGS += -ffp-model=precise -ffp-contract=fast -fno-math-errno
FCFLAGS += -ffp-contract=fast
endif # ?STRICT
ifneq ($(findstring ibm,$(CC)),ibm)
CFLAGS += -fprotect-parens
CXXFLAGS += -fprotect-parens
endif # !ibm
FCFLAGS += -fhonor-infinities -fhonor-nans
ifndef VECLEN
CFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
CXXFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
FCFLAGS += -fno-omit-frame-pointer
endif # !VECLEN
ifneq ($(findstring ibm,$(CC)),ibm)
CFLAGS += -Wno-overriding-option -Wno-deprecated-octal-literals
CXXFLAGS += -Wno-overriding-option -Wno-deprecated-octal-literals -Wno-return-type-c-linkage
endif # !ibm
ifdef OPENMP
ifeq ($(OPENMP),cilk)
PFLAGS += -DPVN_CILK=3
CFLAGS += -fopencilk -fopenmp-simd
CXXFLAGS += -fopencilk -fopenmp-simd
else # !cilk
PFLAGS += -DPVN_OPENMP=$(OPENMP)
CFLAGS += -fopenmp
CXXFLAGS += -fopenmp
FCFLAGS += -fopenmp
endif # ?cilk
else # !OPENMP
CFLAGS += -fopenmp-simd
CXXFLAGS += -fopenmp-simd
endif # ?OPENMP
ifndef NATIVE
NATIVE=native
endif # !NATIVE
ifndef MARCH
MARCH=$(NATIVE)
endif # !MARCH
ifeq ($(findstring BSD,$(OS)),BSD)
ifeq ($(ARCH),x86_64)
CFLAGS += -march=$(MARCH)
CXXFLAGS += -march=$(MARCH)
FCFLAGS += -march=$(MARCH)
NATIVE_MARCH=-march=$(NATIVE)
else # !x86_64
CFLAGS += -mcpu=$(MARCH)
CXXFLAGS += -mcpu=$(MARCH)
FCFLAGS += -mcpu=$(MARCH)
NATIVE_MARCH=-mcpu=$(NATIVE)
endif # ?x86_64
else # !BSD
CFLAGS += -march=$(MARCH)
CXXFLAGS += -march=$(MARCH)
FCFLAGS += -march=$(MARCH)
NATIVE_MARCH=-march=$(NATIVE)
endif # ?BSD
