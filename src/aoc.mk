ARFLAGS=rsv
CC=$(COMPILER_PREFIX)aoc$(COMPILER_SUFFIX)
CXX=$(COMPILER_PREFIX)aoc++$(COMPILER_SUFFIX)
FC=$(COMPILER_PREFIX)aof$(COMPILER_SUFFIX)
ifdef NDEBUG
PFLAGS=-DNDEBUG=$(NDEBUG)
CFLAGS=-O$(NDEBUG) -fno-math-errno -fvectorize -fslp-vectorize
CXXFLAGS=-O$(NDEBUG) -fno-math-errno -fvectorize -fslp-vectorize
FCFLAGS=-cpp -O$(NDEBUG) -fvectorize -fslp-vectorize
else # DEBUG
PFLAGS=-DPVN_DEBUG=STDERR_FILENO
CFLAGS=-Og -g
CXXFLAGS=-Og -g
FCFLAGS=-cpp -O0 -g -finit-local-zero
endif # ?NDEBUG
ifeq ($(OS),Linux)
PFLAGS += -D_GNU_SOURCE -D_LARGEFILE64_SOURCE
endif # Linux
CFLAGS += -std=gnu2y -fPIC -pthread
CXXFLAGS += -std=gnu++2c -fPIC -pthread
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
CFLAGS += -fprotect-parens
CXXFLAGS += -fprotect-parens
FCFLAGS += -fhonor-infinities -fhonor-nans
ifndef VECLEN
CFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
CXXFLAGS += -fexceptions -fasynchronous-unwind-tables -fno-omit-frame-pointer
FCFLAGS += -fno-omit-frame-pointer
endif # !VECLEN
CFLAGS += -Wno-overriding-option
CXXFLAGS += -Wno-overriding-option
ifdef OPENMP
PFLAGS += -DPVN_OPENMP=$(OPENMP)
CFLAGS += -fopenmp
CXXFLAGS += -fopenmp
FCFLAGS += -fopenmp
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
CFLAGS += -march=$(MARCH)
CXXFLAGS += -march=$(MARCH)
FCFLAGS += -march=$(MARCH)
NATIVE_MARCH=-march=$(NATIVE)
