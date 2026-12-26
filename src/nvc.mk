ARFLAGS=rsv
CC=$(COMPILER_PREFIX)nvc$(COMPILER_SUFFIX)
CXX=$(COMPILER_PREFIX)nvc++$(COMPILER_SUFFIX)
FC=$(COMPILER_PREFIX)nvfortran$(COMPILER_SUFFIX)
ifdef NDEBUG
PFLAGS=-DNDEBUG=$(NDEBUG)
CFLAGS=-O$(NDEBUG)
CXXFLAGS=-O$(NDEBUG)
FCFLAGS=-Mpreprocess -O$(NDEBUG)
else # DEBUG
PFLAGS=-DPVN_DEBUG=STDERR_FILENO
CFLAGS=-O0 -g -Mbounds -Mchkstk
CXXFLAGS=-O0 -g -Mbounds -Mchkstk
FCFLAGS=-Mpreprocess -O0 -g -Mbounds -Mchkptr -Mchkstk
endif # ?NDEBUG
PFLAGS += -D_GNU_SOURCE -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64 -D_TIME_BITS=64 #-DPIC
ifdef STRICT
PFLAGS += -DPVN_STRICT=$(STRICT)
endif # STRICT
ifndef NATIVE
NATIVE=native
endif # !NATIVE
ifndef MARCH
MARCH=$(NATIVE)
endif # !MARCH
CFLAGS += -std=gnu23 -fpic -Kieee -Mcache_align -Mfma -Mint128 -Mm128 -Mnodaz -Mnoflushz -Mnofpapprox -Mnofprelaxed -Mno-recip-div -nvmalloc -pthread -tp=$(MARCH) # -Minfo
CXXFLAGS += -std=gnu++26 -fpic -Kieee -Mcache_align -Mfma -Mint128 -Mm128 -Mnodaz -Mnoflushz -Mnofpapprox -Mnofprelaxed -Mno-recip-div -nvmalloc -pthread -tp=$(MARCH) # -Minfo
FCFLAGS += -fpic -Kieee -Mdclchk -Mfma -Mnodaz -Mnoflushz -Mnofpapprox -Mnofprelaxed -Mno-recip-div -Mlarge_arrays -Mrecursive -Mstack_arrays -nvmalloc -pthread -tp=$(MARCH)
ifndef VECLEN
CFLAGS += -Mframe -traceback # -Meh_frame
CXXFLAGS += -Mframe -traceback # -Meh_frame
FCFLAGS += -Mframe -traceback
endif # !VECLEN
ifdef OPENMP
PFLAGS += -DPVN_OPENMP=$(OPENMP)
CFLAGS += -mp
CXXFLAGS += -mp
FCFLAGS += -mp
endif # OPENMP
CFLAGS += --diag_remark bad_float_operation_result --diag_remark branch_past_initialization --diag_remark integer_sign_change --diag_remark stdc_pragma_unsupported
NATIVE_MARCH=-tp=$(NATIVE)
