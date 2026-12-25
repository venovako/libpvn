#if (defined(__INTEL_CLANG_COMPILER) || defined(__INTEL_LLVM_COMPILER) || defined(__INTEL_COMPILER))
#include <mathimf.h>
#else /* !Intel */
#ifdef __cplusplus
#include <complex>
#include <cmath>
#else /* !__cplusplus */
#include <complex.h>
#include <math.h>
#endif /* ?__cplusplus */
#endif /* ?Intel */

#if (defined(__GNUC__) && !defined(__clang__) && !defined(__NVCOMPILER))
_Float128 complex
#ifdef _WIN32
CHK_CMPLX
#else /* !_WIN32 */
chk_cmplx_
#endif /* ?_WIN32 */
(const _Float128 complex *const a, const _Float128 complex *const b)
{
  return *a + *b;
}
#else /* !gfortran */
void
#ifdef _WIN32
CHK_CMPLX
#else /* !_WIN32 */
chk_cmplx_
#endif /* ?_WIN32 */
(double complex *const c, const double complex *const a, const double complex *const b)
{
  *c = *a + *b;
}
#endif /* ?gfortran */
