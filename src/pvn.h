#ifndef PVN_H
#define PVN_H

#ifdef PVN_INTEL_COMPILER
#error PVN_INTEL_COMPILER already defined
#else /* !PVN_INTEL_COMPILER */
#ifdef __INTEL_COMPILER
#ifndef __INTEL_COMPILER_UPDATE
#error __INTEL_COMPILER is defined but __INTEL_COMPILER_UPDATE is not
#else /* __INTEL_COMPILER_UPDATE */
#define PVN_INTEL_COMPILER ((__INTEL_COMPILER * 100 + __INTEL_COMPILER_UPDATE) * 100)
#warning icc is DEPRECATED and known NOT to work
#endif /* ?__INTEL_COMPILER_UPDATE */
#else /* !__INTEL_COMPILER */
#ifdef __INTEL_CLANG_COMPILER
#ifndef __INTEL_LLVM_COMPILER
#error __INTEL_CLANG_COMPILER is defined but __INTEL_LLVM_COMPILER is not
#else /* __INTEL_LLVM_COMPILER */
#if (__INTEL_CLANG_COMPILER != __INTEL_LLVM_COMPILER)
#error __INTEL_CLANG_COMPILER and __INTEL_LLVM_COMPILER differ
#else /* __INTEL_CLANG_COMPILER == __INTEL_LLVM_COMPILER */
#define PVN_INTEL_COMPILER __INTEL_CLANG_COMPILER
#endif /* __INTEL_CLANG_COMPILER ?= __INTEL_LLVM_COMPILER */
#endif /* ?__INTEL_LLVM_COMPILER */
#else /* !__INTEL_CLANG_COMPILER */
#ifdef __INTEL_LLVM_COMPILER
#error __INTEL_LLVM_COMPILER is defined but __INTEL_CLANG_COMPILER is not
#endif /* __INTEL_LLVM_COMPILER */
#endif /* ?__INTEL_CLANG_COMPILER */
#endif /* ?__INTEL_COMPILER */
#endif /* ?PVN_INTEL_COMPILER */

#ifdef PVN_NVIDIA_COMPILER
#error PVN_NVIDIA_COMPILER already defined
#else /* !PVN_NVIDIA_COMPILER */
#ifdef __NVCOMPILER
#ifdef __NVCOMPILER_LLVM__
#ifdef __NVCOMPILER_MAJOR__
#ifdef __NVCOMPILER_MINOR__
#ifdef __NVCOMPILER_PATCHLEVEL__
#define PVN_NVIDIA_COMPILER ((__NVCOMPILER_MAJOR__ * 100 + __NVCOMPILER_MINOR__) * 100 + __NVCOMPILER_PATCHLEVEL__)
#endif /* __NVCOMPILER_PATCHLEVEL__ */
#endif /* __NVCOMPILER_MINOR__ */
#endif /* __NVCOMPILER_MAJOR__ */
#endif /* __NVCOMPILER_LLVM__ */
#endif /* __NVCOMPILER */
#endif /* ?PVN_NVIDIA_COMPILER */

#ifdef PVN_CLANG_COMPILER
#error PVN_CLANG_COMPILER already defined
#else /* !PVN_CLANG_COMPILER */
#ifndef PVN_INTEL_COMPILER
#ifndef PVN_NVIDIA_COMPILER
#ifdef __clang__
#ifdef __clang_major__
#ifdef __clang_minor__
#ifdef __clang_patchlevel__
#define PVN_CLANG_COMPILER ((__clang_major__ * 100 + __clang_minor__) * 100 + __clang_patchlevel__)
#endif /* __clang_patchlevel__ */
#endif /* __clang_minor__ */
#endif /* __clang_major__ */
#endif /* __clang__ */
#endif /* !PVN_NVIDIA_COMPILER */
#endif /* !PVN_INTEL_COMPILER */
#endif /* ?PVN_CLANG_COMPILER */

#ifdef PVN_GNU_COMPILER
#error PVN_GNU_COMPILER already defined
#else /* !PVN_GNU_COMPILER */
#ifndef PVN_INTEL_COMPILER
#ifndef PVN_NVIDIA_COMPILER
#ifndef PVN_CLANG_COMPILER
#ifdef __GNUC__
#ifdef __GNUC_MINOR__
#ifdef __GNUC_PATCHLEVEL__
#define PVN_GNU_COMPILER ((__GNUC__ * 100 + __GNUC_MINOR__) * 100 + __GNUC_PATCHLEVEL__)
#endif /* __GNUC_PATCHLEVEL__ */
#endif /* __GNUC_MINOR__ */
#endif /* __GNUC__ */
#endif /* !PVN_CLANG_COMPILER */
#endif /* !PVN_NVIDIA_COMPILER */
#endif /* !PVN_INTEL_COMPILER */
#endif /* ?PVN_GNU_COMPILER */

#if (!defined(PVN_INTEL_COMPILER) && !defined(PVN_NVIDIA_COMPILER) && !defined(PVN_CLANG_COMPILER) && !defined(PVN_GNU_COMPILER))
#warning UNKNOWN COMPILER (all bets are off)
#endif /* ?COMPILER */

#ifdef _WIN32
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif /* !_USE_MATH_DEFINES */
#endif /* _WIN32 */

#ifdef PVN_INTEL_COMPILER
#include <mathimf.h>
#ifdef __cplusplus
#include <complex>
#endif /* __cplusplus */
#else /* !PVN_INTEL_COMPILER */
#ifdef __cplusplus
#include <complex>
#include <cmath>
#else /* !__cplusplus */
#include <complex.h>
#include <math.h>
#endif /* ?__cplusplus */
#endif /* ?PVN_INTEL_COMPILER */

/* This HACK makes the pvn*.h headers C++-friendly again.
   If a C++ code includes pvn.h, it will `see' std::complex<T> types in the
   headers, but libpvn itself remains C-only, with the corresponding native
   T complex types in the implementation.  This depends on the identical
   memory representation and alignment of the C and the C++ complex types.
*/
#ifndef PVN_COMPLEX_T
#ifdef __cplusplus
#define PVN_COMPLEX_T(T) std::complex<T>
#else /* !__cplusplus */
#define PVN_COMPLEX_T(T) T complex
#endif /* ?__cplusplus */
#else /* PVN_COMPLEX_T */
#error PVN_COMPLEX_T already defined
#endif /* ?PVN_COMPLEX_T */

#ifdef __cplusplus
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfenv>
#include <cfloat>
#include <cinttypes>
#include <climits>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#else /* !__cplusplus */
#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <fenv.h>
#include <float.h>
#include <inttypes.h>
#include <limits.h>
#include <signal.h>
#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#endif /* ?__cplusplus */

#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#ifdef _WIN32
typedef void (*sig_t)(int);
#include <io.h>
#else /* !_WIN32 */
#include <dlfcn.h>
#include <getopt.h>
#include <sys/uio.h>
#include <execinfo.h>
#include <pthread.h>
#include <search.h>
#include <sys/time.h>
#include <unistd.h>
#endif /* ?_WIN32 */
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#include <omp.h>
#endif /* PVN_OPENMP */
#ifdef PVN_MPI
#include "mpi.h"
#endif /* PVN_MPI */

#include "pvn_ext.h"

#ifndef PVN_FABI
#ifdef _WIN32
#ifdef PVN_MINGW64
#define PVN_FABI(P,W) P##_
#else /* !PVN_MINGW64 */
#define PVN_FABI(P,W) W
#endif /* ?PVN_MINGW64 */
#else /* !_WIN32 */
#define PVN_FABI(P,W) P##_
#endif /* ?_WIN32 */
#endif /* !PVN_FABI */

/* See, e.g.,
   https://gcc.gnu.org/onlinedocs/gfortran/Argument-passing-conventions.html
   https://flang.llvm.org/docs/Calls.html
*/
#ifndef PVN_STRLENF
#define PVN_STRLENF size_t
#endif /* !PVN_STRLENF */

/* See, e.g,
   https://gcc.gnu.org/onlinedocs/gcc/Attributes.html
   https://clang.llvm.org/docs/AttributeReference.html
   https://en.cppreference.com/cpp/language/attributes
   https://gcc.gnu.org/onlinedocs/cpp/Standard-Predefined-Macros.html
*/
#ifndef PVN_NO_PROF
#ifdef PVN_PROFILE
#if ((defined(__cplusplus) && (__cplusplus >= 201103L)) || (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)))
#define PVN_NO_PROF(Q) [[gnu::no_instrument_function]] Q
#else /* old */
#define PVN_NO_PROF(Q) Q __attribute__((no_instrument_function))
#endif /* ?new */
#else /* !PVN_PROFILE */
#define PVN_NO_PROF(Q) Q
#endif /* ?PVN_PROFILE */
#else /* PVN_NO_PROF */
#error PVN_NO_PROF already defined
#endif /* ?PVN_NO_PROF */

#ifndef PVN_THREAD_LOCAL
#if ((defined(__cplusplus) && (__cplusplus >= 201103L)) || (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)))
#define PVN_THREAD_LOCAL thread_local
#else /* old */
#define PVN_THREAD_LOCAL __thread
#endif /* ?new */
#else /* PVN_THREAD_LOCAL */
#error PVN_THREAD_LOCAL already defined
#endif /* ?PVN_THREAD_LOCAL */

#ifndef PVN_ASSERT
#ifdef NDEBUG
#if (defined(__cplusplus) && (__cplusplus >= 202302L))
#define PVN_ASSERT(cond) [[assume(cond)]]
#else /* !__cplusplus */
#if defined(PVN_INTEL_COMPILER)
#define PVN_ASSERT(cond) __assume(cond)
#elif defined(PVN_GNU_COMPILER)
#if (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L))
#define PVN_ASSERT(cond) [[gnu::assume(cond)]]
#else /* __STDC_VERSION__ < 202311L */
#define PVN_ASSERT(cond) __attribute__((assume(cond)))
#endif /* ?__STDC_VERSION__ */
#elif (defined(PVN_NVIDIA_COMPILER) || defined(PVN_CLANG_COMPILER))
#define PVN_ASSERT(cond) __builtin_assume(cond)
#else /* unsupported compiler */
#define PVN_ASSERT(cond) assert(cond)
#endif /* ?compiler */
#endif /* ?__cplusplus */
#else /* !NDEBUG */
#define PVN_ASSERT(cond) assert(cond)
#endif /* ?NDEBUG */
#else /* PVN_ASSERT */
#error PVN_ASSERT already defined
#endif /* ?PVN_ASSERT */

#ifndef PVN_LF64
#ifdef _LARGEFILE64_SOURCE
#define PVN_LF64 O_LARGEFILE
#else /* !_LARGEFILE64_SOURCE */
#define PVN_LF64 0
#endif /* ?_LARGEFILE64_SOURCE */
#else /* PVN_LF64 */
#error PVN_LF64 already defined
#endif /* ?PVN_LF64 */

#ifndef PVN_SORT
#define PVN_SORT qsort
#endif /* !PVN_SORT */

/* the constants have been taken from the GCC's quadmath.h and modified */
#ifdef PVN_QUADMATH
#ifdef __MATHIMF_H_INCLUDED
#ifndef FLT128_MAX
#define FLT128_MAX 1.18973149535723176508575932662800702E+4932q
#else /* FLT128_MAX */
#error FLT128_MAX already defined
#endif /* ?FLT128_MAX */
#ifndef FLT128_MIN
#define FLT128_MIN 3.36210314311209350626267781732175260E-4932q
#else /* FLT128_MIN */
#error FLT128_MIN already defined
#endif /* ?FLT128_MIN */
#ifndef FLT128_EPSILON
#define FLT128_EPSILON 1.92592994438723585305597794258492732E-34q
#else /* FLT128_EPSILON */
#error FLT128_EPSILON already defined
#endif /* ?FLT128_EPSILON */
#ifndef FLT128_TRUE_MIN
#define FLT128_TRUE_MIN 6.475175119438025110924438958227646552E-4966q
#else /* FLT128_TRUE_MIN */
#error FLT128_TRUE_MIN already defined
#endif /* !FLT128_TRUE_MIN */
#ifndef FLT128_MANT_DIG
#define FLT128_MANT_DIG 113
#else /* FLT128_MANT_DIG */
#error FLT128_MANT_DIG already defined
#endif /* ?FLT128_MANT_DIG */
#ifndef FLT128_MAX_EXP
#define FLT128_MAX_EXP 16384
#else /* FLT128_MAX_EXP */
#error FLT128_MAX_EXP already defined
#endif /* ?FLT128_MAX_EXP */
#ifndef FLT128_MIN_EXP
#define FLT128_MIN_EXP (-16381)
#else /* FLT128_MIN_EXP */
#error FLT128_MIN_EXP already defined
#endif /* ?FLT128_MIN_EXP */
EXTERN_C _Float128 __copysignq(_Float128, _Float128);
EXTERN_C _Float128 __fabsq(_Float128);
EXTERN_C _Float128 __fmaq(_Float128, _Float128, _Float128);
EXTERN_C _Float128 __fmaxq(_Float128, _Float128);
EXTERN_C _Float128 __fminq(_Float128, _Float128);
EXTERN_C _Float128 __frexpq(_Float128, int*);
EXTERN_C _Float128 __invsqrtq(_Float128);
EXTERN_C int __isfiniteq(_Float128);
EXTERN_C int __isnormalq(_Float128);
EXTERN_C _Float128 __hypotq(_Float128, _Float128);
EXTERN_C _Float128 __powq(_Float128, _Float128);
EXTERN_C _Float128 __scalbnq(_Float128, int);
EXTERN_C _Float128 __sqrtq(_Float128);
#ifndef copysignq
#define copysignq __copysignq
#else /* copysignq */
#error copysignq already defined
#endif /* ?copysignq */
#ifndef fabsq
#define fabsq __fabsq
#else /* fabsq */
#error fabsq already defined
#endif /* ?fabsq */
#ifndef fmaq
#define fmaq __fmaq
#else /* fmaq */
#error fmaq already defined
#endif /* ?fmaq */
#ifndef fmaxq
#define fmaxq __fmaxq
#else /* fmaxq */
#error fmaxq already defined
#endif /* ?fmaxq */
#ifndef fminq
#define fminq __fminq
#else /* fminq */
#error fminq already defined
#endif /* ?fminq */
#ifndef frexpq
#define frexpq __frexpq
#else /* frexpq */
#error frexpq already defined
#endif /* ?frexpq */
#ifndef isfiniteq
#define isfiniteq __isfiniteq
#else /* isfiniteq */
#error isfiniteq already defined
#endif /* ?isfiniteq */
#ifndef isnormalq
#define isnormalq __isnormalq
#else /* isnormalq */
#error isnormalq already defined
#endif /* ?isnormalq */
#ifndef powq
#define powq __powq
#else /* powq */
#error powq already defined
#endif /* ?powq */
#ifndef scalbnq
#define scalbnq __scalbnq
#else /* scalbnq */
#error scalbnq already defined
#endif /* ?scalbnq */
#if (!defined(_WIN32) || defined(_DLL))
EXTERN_C int quadmath_snprintf(char *str, size_t size, const char *format, ...);
EXTERN_C _Float128 strtoflt128 (const char *s, char **sp);
#endif /* !_WIN32 || _DLL */
#else /* !__MATHIMF_H_INCLUDED */
#ifdef __GNUC__
#include <quadmath.h>
#ifndef FLT128_TRUE_MIN
#define FLT128_TRUE_MIN FLT128_DENORM_MIN
#else /* FLT128_TRUE_MIN */
#error FLT128_TRUE_MIN already defined
#endif /* !FLT128_TRUE_MIN */
#ifndef isfiniteq
#define isfiniteq finiteq
#else /* isfiniteq */
#error isfiniteq already defined
#endif /* ?isfiniteq */
#ifndef isnormalq
#define isnormalq(x) (isfiniteq(x) && (fabsq(x) >= FLT128_MIN))
#else /* isnormalq */
#error isnormalq already defined
#endif /* ?isnormalq */
#else /* !__GNUC__ */
#error quad-precision math not supported
#endif /* ?__GNUC__ */
#endif /* ?__MATHIMF_H_INCLUDED */
#endif /* PVN_QUADMATH */

#ifdef _WIN32
#ifndef ssize_t
#define ssize_t long long
#endif /* !ssize_t */
#ifndef off_t
#define off_t ssize_t
#endif /* !off_t */
/* TODO: work-around for some internal compiler errors, remove when not needed */
#define __builtin_frexpl frexpl
#include "../inc/getdelim.h"
#include "../inc/getopt.h"
#include "../inc/qsort_r.h"
#endif /* _WIN32 */

#ifdef __AVX__
#include <immintrin.h>
#include <cpuid.h>
#ifdef PVN_CLANG_COMPILER
#include <x86intrin.h>
#endif /* clang */
#endif /* __AVX__ */
#ifdef __PPC__
#include <sys/platform/ppc.h>
#endif /* __PPC__ */

#ifdef PVN_CILK
PVN_EXTERN_C unsigned PVN_FABI(pvn_cilk_nworkers,PVN_CILK_NWORKERS)();
#else /* !PVN_CILK */
#define cilk_for for
#define cilk_scope
#define cilk_spawn
#endif /* ?PVN_CILK */

#if (defined(__cplusplus) && (__cplusplus >= 201703L))
#define register
#endif /* no register keyword in the `modern' C++ */

#include "pvn_aux.h"
#include "pvn_bio.h"
#include "pvn_bmp.h"
#include "pvn_cjs.h"
#include "pvn_crm.h"
#include "pvn_det.h"
#include "pvn_cma.h"
#include "pvn_djs.h"
#include "pvn_err.h"
#include "pvn_ev2.h"
#include "pvn_fmt.h"
#include "pvn_jv2.h"
#include "pvn_lds.h"
#include "pvn_mem.h"
#include "pvn_mm2.h"
#include "pvn_nrm.h"
#include "pvn_plt.h"
#include "pvn_ran.h"
#include "pvn_sv2.h"
#include "pvn_tar.h"
#include "pvn_vec.h"
#include "pvn_vis.h"
#include "pvn_lock.h"
#ifndef _WIN32
#include "pvn_prof.h"
#endif /* !_WIN32 */
#include "pvn_timer.h"
#ifdef PVN_MPI
#include "pvn_mpi.h"
#endif /* PVN_MPI */

#ifdef PVN_GMP
#include "gmp.h"
#include "pvn_gmp.h"
#endif /* PVN_GMP */
#ifdef PVN_MPFR
#ifdef PVN_QUADMATH
#define MPFR_WANT_FLOAT128 _Float128
#define mpfrFloat128 _Float128
#endif /* PVN_QUADMATH */
#include "mpfr.h"
#include "pvn_mpfr.h"
#endif /* PVN_MPFR */
#ifdef PVN_MPC
#include "mpc.h"
#include "pvn_mpc.h"
#endif /* PVN_MPC */

static inline int pvn_le()
{
  const int one = 1;
  return (int)*(const char*)&one;
}
PVN_EXTERN_C int PVN_FABI(pvn_le,PVN_LE)();

static inline int pvn_omp()
{
  return
#ifdef _OPENMP
    _OPENMP
#else /* !_OPENMP */
    0
#endif /* ?_OPENMP */
    ;
}
PVN_EXTERN_C int PVN_FABI(pvn_omp,PVN_OMP)();

PVN_EXTERN_C int PVN_FABI(c_math_err,C_MATH_ERR)();

#endif /* !PVN_H */
