#include "pvn.h"

#ifdef PVN_TEST
int main(int argc, char *argv[])
{
  if ((argc != 5) && (argc != 7)) {
    (void)fprintf(stderr, "%s ar ai br bi [cr ci]\n", *argv);
    return EXIT_FAILURE;
  }
  const double ar = atof(argv[1]);
  const double ai = atof(argv[2]);
  const double br = atof(argv[3]);
  const double bi = atof(argv[4]);
  char s[26] = { '\0' };
  if (argc == 7) {
    const double cr = atof(argv[5]);
    const double ci = atof(argv[6]);
    double dr = 0.0, di = 0.0;
    pvn_zfma(&dr, &di, ar, ai, br, bi, cr, ci);
    (void)printf("pvn_zfma=(%s,", pvn_dtoa(s, dr));
    (void)printf("%s)\n", pvn_dtoa(s, di));
  }
  else {
    double cr = 0.0, ci = 0.0;
    pvn_zmul(&cr, &ci, ar, ai, br, bi);
    (void)printf("pvn_zmul=(%s,", pvn_dtoa(s, cr));
    (void)printf("%s)\n", pvn_dtoa(s, ci));
    pvn_zdiv(&cr, &ci, ar, ai, br, bi);
    (void)printf("pvn_zdiv=(%s,", pvn_dtoa(s, cr));
    (void)printf("%s)\n", pvn_dtoa(s, ci));
  }
  return EXIT_SUCCESS;
}
#else /* !PVN_TEST */
void PVN_FABI(pvn_cmul,PVN_CMUL)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_cmul(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_cdiv,PVN_CDIV)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_cdiv(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_cfma,PVN_CFMA)(float *const dr, float *const di, const float *const ar, const float *const ai, const float *const br, const float *const bi, const float *const cr, const float *const ci)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  pvn_cfma(dr, di, *ar, *ai, *br, *bi, *cr, *ci);
}

void PVN_FABI(pvn_cfmma,PVN_CFMMA)(float *const er, float *const ei, const float *const ar, const float *const ai, const float *const br, const float *const bi, const float *const cr, const float *const ci, const float *const dr, const float *const di)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  pvn_cfmma(er, ei, *ar, *ai, *br, *bi, *cr, *ci, *dr, *di);
}

void PVN_FABI(pvn_zmul,PVN_ZMUL)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_zmul(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_zdiv,PVN_ZDIV)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_zdiv(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_zfma,PVN_ZFMA)(double *const dr, double *const di, const double *const ar, const double *const ai, const double *const br, const double *const bi, const double *const cr, const double *const ci)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  pvn_zfma(dr, di, *ar, *ai, *br, *bi, *cr, *ci);
}

void PVN_FABI(pvn_zfmma,PVN_ZFMMA)(double *const er, double *const ei, const double *const ar, const double *const ai, const double *const br, const double *const bi, const double *const cr, const double *const ci, const double *const dr, const double *const di)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  pvn_zfmma(er, ei, *ar, *ai, *br, *bi, *cr, *ci, *dr, *di);
}

void PVN_FABI(pvn_wmul,PVN_WMUL)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_wmul(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_wdiv,PVN_WDIV)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_wdiv(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_wfma,PVN_WFMA)(long double *const dr, long double *const di, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  pvn_wfma(dr, di, *ar, *ai, *br, *bi, *cr, *ci);
}

void PVN_FABI(pvn_wfmma,PVN_WFMMA)(long double *const er, long double *const ei, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci, const long double *const dr, const long double *const di)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  pvn_wfmma(er, ei, *ar, *ai, *br, *bi, *cr, *ci, *dr, *di);
}
#ifdef PVN_QUADMATH
void PVN_FABI(pvn_ymul,PVN_YMUL)(_Float128 *const cr, _Float128 *const ci, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_ymul(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_ydiv,PVN_YDIV)(_Float128 *const cr, _Float128 *const ci, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_ydiv(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_yfma,PVN_YFMA)(_Float128 *const dr, _Float128 *const di, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi, const _Float128 *const cr, const _Float128 *const ci)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  pvn_yfma(dr, di, *ar, *ai, *br, *bi, *cr, *ci);
}

void PVN_FABI(pvn_yfmma,PVN_YFMMA)(_Float128 *const er, _Float128 *const ei, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi, const _Float128 *const cr, const _Float128 *const ci, const _Float128 *const dr, const _Float128 *const di)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  pvn_yfmma(er, ei, *ar, *ai, *br, *bi, *cr, *ci, *dr, *di);
}
#else /* !PVN_QUADMATH */
void PVN_FABI(pvn_ymul,PVN_YMUL)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_wmul(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_ydiv,PVN_YDIV)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  pvn_wdiv(cr, ci, *ar, *ai, *br, *bi);
}

void PVN_FABI(pvn_yfma,PVN_YFMA)(long double *const dr, long double *const di, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  pvn_wfma(dr, di, *ar, *ai, *br, *bi, *cr, *ci);
}

void PVN_FABI(pvn_yfmma,PVN_YFMMA)(long double *const er, long double *const ei, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci, const long double *const dr, const long double *const di)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  pvn_wfmma(er, ei, *ar, *ai, *br, *bi, *cr, *ci, *dr, *di);
}
#endif /* ?PVN_QUADMATH */

#ifdef __AVX512F__
void PVN_FABI(pvn_zmulc,PVN_ZMULC)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  alignas(64) float x[16];
  alignas(64) int t[16];
  _mm512_storeu_ps(cr, _mm512_xor_ps(_mm512_loadu_ps(ai), _mm512_set1_ps(-0.0f)));
  (void)PVN_FABI(pvn_zdetf,PVN_ZDETF)(ar, cr, br, bi, x, t, ci);
  (void)PVN_FABI(pvn_zdetf,PVN_ZDETF)(ar, ai, bi, br, x, t, cr);
}

void PVN_FABI(pvn_zdivc,PVN_ZDIVC)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  alignas(64) float xd[16], xn[16];
  alignas(64) int td[16], tn[16];
  _mm512_storeu_ps(cr, _mm512_xor_ps(_mm512_loadu_ps(bi), _mm512_set1_ps(-0.0f)));
  (void)PVN_FABI(pvn_zdetf,PVN_ZDETF)(br, cr, bi, br, xd, td, ci);
  register const __m512 _xd = _mm512_load_ps(xd);
  register const __m512i _td = _mm512_load_epi32(td);
  (void)PVN_FABI(pvn_zdetf,PVN_ZDETF)(ar, ai, cr, br, xn, tn, ci);
  register __m512 _xn = _mm512_load_ps(xn);
  register __m512i _tn = _mm512_load_epi32(tn);
  _mm512_storeu_ps(cr, _mm512_scalef_ps(_mm512_div_ps(_xn, _xd), _mm512_cvtepi32_ps(_mm512_sub_epi32(_tn, _td))));
  (void)PVN_FABI(pvn_zdetf,PVN_ZDETF)(ai, ar, bi, br, xn, tn, ci);
  _xn = _mm512_load_ps(xn);
  _tn = _mm512_load_epi32(tn);
  _mm512_storeu_ps(ci, _mm512_scalef_ps(_mm512_div_ps(_xn, _xd), _mm512_cvtepi32_ps(_mm512_sub_epi32(_tn, _td))));
}

void PVN_FABI(pvn_zmulz,PVN_ZMULZ)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  alignas(64) double x[8];
  alignas(32) int t[8];
  _mm512_storeu_pd(cr, _mm512_xor_pd(_mm512_loadu_pd(ai), _mm512_set1_pd(-0.0)));
  (void)PVN_FABI(pvn_zdet,PVN_ZDET)(ar, cr, br, bi, x, t, ci);
  (void)PVN_FABI(pvn_zdet,PVN_ZDET)(ar, ai, bi, br, x, t, cr);
}

void PVN_FABI(pvn_zdivz,PVN_ZDIVZ)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi)
{
  PVN_ASSERT(ar);
  PVN_ASSERT(ai);
  PVN_ASSERT(br);
  PVN_ASSERT(bi);
  alignas(64) double xd[8], xn[8];
  alignas(32) int td[8], tn[8];
  _mm512_storeu_pd(cr, _mm512_xor_pd(_mm512_loadu_pd(bi), _mm512_set1_pd(-0.0)));
  (void)PVN_FABI(pvn_zdet,PVN_ZDET)(br, cr, bi, br, xd, td, ci);
  register const __m512d _xd = _mm512_load_pd(xd);
  register const __m256i _td = _mm256_load_si256((__m256i*)td);
  (void)PVN_FABI(pvn_zdet,PVN_ZDET)(ar, ai, cr, br, xn, tn, ci);
  register __m512d _xn = _mm512_load_pd(xn);
  register __m256i _tn = _mm256_load_si256((__m256i*)tn);
  _mm512_storeu_pd(cr, _mm512_scalef_pd(_mm512_div_pd(_xn, _xd), _mm512_cvtepi32_pd(_mm256_sub_epi32(_tn, _td))));
  (void)PVN_FABI(pvn_zdet,PVN_ZDET)(ai, ar, bi, br, xn, tn, ci);
  _xn = _mm512_load_pd(xn);
  _tn = _mm256_load_si256((__m256i*)tn);
  _mm512_storeu_pd(ci, _mm512_scalef_pd(_mm512_div_pd(_xn, _xd), _mm512_cvtepi32_pd(_mm256_sub_epi32(_tn, _td))));
}
#endif /* __AVX512F__ */

#if (defined(__GNUC__) && !(defined(__INTEL_CLANG_COMPILER) || defined(__INTEL_LLVM_COMPILER) || defined(__INTEL_COMPILER)))
float complex PVN_FABI(pvn_mulc,PVN_MULC)(const float complex *const a, const float complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  float complex c;
  PVN_FABI(pvn_cmul,PVN_CMUL)((float*)&c, (float*)&c + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1);
  return c;
}

float complex PVN_FABI(pvn_divc,PVN_DIVC)(const float complex *const a, const float complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  float complex c;
  PVN_FABI(pvn_cdiv,PVN_CDIV)((float*)&c, (float*)&c + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1);
  return c;
}

float complex PVN_FABI(pvn_fmac,PVN_FMAC)(const float complex *const a, const float complex *const b, const float complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  float complex d;
  PVN_FABI(pvn_cfma,PVN_CFMA)((float*)&d, (float*)&d + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1, (const float*)c, (const float*)c + 1);
  return d;
}

float complex PVN_FABI(pvn_fmmac,PVN_FMMAC)(const float complex *const a, const float complex *const b, const float complex *const c, const float complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  float complex e;
  PVN_FABI(pvn_cfmma,PVN_CFMMA)((float*)&e, (float*)&e + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1, (const float*)c, (const float*)c + 1, (const float*)d, (const float*)d + 1);
  return e;
}

double complex PVN_FABI(pvn_mulz,PVN_MULZ)(const double complex *const a, const double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  double complex c;
  PVN_FABI(pvn_zmul,PVN_ZMUL)((double*)&c, (double*)&c + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1);
  return c;
}

double complex PVN_FABI(pvn_divz,PVN_DIVZ)(const double complex *const a, const double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  double complex c;
  PVN_FABI(pvn_zdiv,PVN_ZDIV)((double*)&c, (double*)&c + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1);
  return c;
}

double complex PVN_FABI(pvn_fmaz,PVN_FMAZ)(const double complex *const a, const double complex *const b, const double complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  double complex d;
  PVN_FABI(pvn_zfma,PVN_ZFMA)((double*)&d, (double*)&d + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1, (const double*)c, (const double*)c + 1);
  return d;
}

double complex PVN_FABI(pvn_fmmaz,PVN_FMMAZ)(const double complex *const a, const double complex *const b, const double complex *const c, const double complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  double complex e;
  PVN_FABI(pvn_zfmma,PVN_ZFMMA)((double*)&e, (double*)&e + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1, (const double*)c, (const double*)c + 1, (const double*)d, (const double*)d + 1);
  return e;
}

long double complex PVN_FABI(pvn_mulw,PVN_MULW)(const long double complex *const a, const long double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  long double complex c;
  PVN_FABI(pvn_wmul,PVN_WMUL)((long double*)&c, (long double*)&c + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1);
  return c;
}

long double complex PVN_FABI(pvn_divw,PVN_DIVW)(const long double complex *const a, const long double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  long double complex c;
  PVN_FABI(pvn_wdiv,PVN_WDIV)((long double*)&c, (long double*)&c + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1);
  return c;
}

long double complex PVN_FABI(pvn_fmaw,PVN_FMAW)(const long double complex *const a, const long double complex *const b, const long double complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  long double complex d;
  PVN_FABI(pvn_wfma,PVN_WFMA)((long double*)&d, (long double*)&d + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1, (const long double*)c, (const long double*)c + 1);
  return d;
}

long double complex PVN_FABI(pvn_fmmaw,PVN_FMMAW)(const long double complex *const a, const long double complex *const b, const long double complex *const c, const long double complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  long double complex e;
  PVN_FABI(pvn_wfmma,PVN_WFMMA)((long double*)&e, (long double*)&e + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1, (const long double*)c, (const long double*)c + 1, (const long double*)d, (const long double*)d + 1);
  return e;
}
#ifdef PVN_QUADMATH
_Float128 complex PVN_FABI(pvn_muly,PVN_MULY)(const _Float128 complex *const a, const _Float128 complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  _Float128 complex c;
  PVN_FABI(pvn_ymul,PVN_YMUL)((_Float128*)&c, (_Float128*)&c + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1);
  return c;
}

_Float128 complex PVN_FABI(pvn_divy,PVN_DIVY)(const _Float128 complex *const a, const _Float128 complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  _Float128 complex c;
  PVN_FABI(pvn_ydiv,PVN_YDIV)((_Float128*)&c, (_Float128*)&c + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1);
  return c;
}

_Float128 complex PVN_FABI(pvn_fmay,PVN_FMAY)(const _Float128 complex *const a, const _Float128 complex *const b, const _Float128 complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  _Float128 complex d;
  PVN_FABI(pvn_yfma,PVN_YFMA)((_Float128*)&d, (_Float128*)&d + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1, (const _Float128*)c, (const _Float128*)c + 1);
  return d;
}

_Float128 complex PVN_FABI(pvn_fmmay,PVN_FMMAY)(const _Float128 complex *const a, const _Float128 complex *const b, const _Float128 complex *const c, const _Float128 complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  _Float128 complex e;
  PVN_FABI(pvn_yfmma,PVN_YFMMA)((_Float128*)&e, (_Float128*)&e + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1, (const _Float128*)c, (const _Float128*)c + 1, (const _Float128*)d, (const _Float128*)d + 1);
  return e;
}
#else /* !PVN_QUADMATH */
long double complex PVN_FABI(pvn_muly,PVN_MULY)(const long double complex *const a, const long double complex *const b)
{
  return PVN_FABI(pvn_mulw,PVN_MULW)(a, b);
}

long double complex PVN_FABI(pvn_divy,PVN_DIVY)(const long double complex *const a, const long double complex *const b)
{
  return PVN_FABI(pvn_divw,PVN_DIVW)(a, b);
}

long double complex PVN_FABI(pvn_fmay,PVN_FMAY)(const long double complex *const a, const long double complex *const b, const long double complex *const c)
{
  return PVN_FABI(pvn_fmaw,PVN_FMAW)(a, b, c);
}

long double complex PVN_FABI(pvn_fmmay,PVN_FMMAY)(const long double complex *const a, const long double complex *const b, const long double complex *const c, const long double complex *const d)
{
  return PVN_FABI(pvn_fmmaw,PVN_FMMAW)(a, b, c, d);
}
#endif /* ?PVN_QUADMATH */
#else /* ifx */
void PVN_FABI(pvn_mulc,PVN_MULC)(float complex *const c, const float complex *const a, const float complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_cmul,PVN_CMUL)((float*)c, (float*)c + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1);
}

void PVN_FABI(pvn_divc,PVN_DIVC)(float complex *const c, const float complex *const a, const float complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_cdiv,PVN_CDIV)((float*)c, (float*)c + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1);
}

void PVN_FABI(pvn_fmac,PVN_FMAC)(float complex *const d, const float complex *const a, const float complex *const b, const float complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_FABI(pvn_cfma,PVN_CFMA)((float*)d, (float*)d + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1, (const float*)c, (const float*)c + 1);
}

void PVN_FABI(pvn_fmmac,PVN_FMMAC)(float complex *const e, const float complex *const a, const float complex *const b, const float complex *const c, const float complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_ASSERT(e);
  PVN_FABI(pvn_cfmma,PVN_CFMMA)((float*)e, (float*)e + 1, (const float*)a, (const float*)a + 1, (const float*)b, (const float*)b + 1, (const float*)c, (const float*)c + 1, (const float*)d, (const float*)d + 1);
}

void PVN_FABI(pvn_mulz,PVN_MULZ)(double complex *const c, const double complex *const a, const double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_zmul,PVN_ZMUL)((double*)c, (double*)c + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1);
}

void PVN_FABI(pvn_divz,PVN_DIVZ)(double complex *const c, const double complex *const a, const double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_zdiv,PVN_ZDIV)((double*)c, (double*)c + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1);
}

void PVN_FABI(pvn_fmaz,PVN_FMAZ)(double complex *const d, const double complex *const a, const double complex *const b, const double complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_FABI(pvn_zfma,PVN_ZFMA)((double*)d, (double*)d + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1, (const double*)c, (const double*)c + 1);
}

void PVN_FABI(pvn_fmmaz,PVN_FMMAZ)(double complex *const e, const double complex *const a, const double complex *const b, const double complex *const c, const double complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_ASSERT(e);
  PVN_FABI(pvn_zfmma,PVN_ZFMMA)((double*)e, (double*)e + 1, (const double*)a, (const double*)a + 1, (const double*)b, (const double*)b + 1, (const double*)c, (const double*)c + 1, (const double*)d, (const double*)d + 1);
}

void PVN_FABI(pvn_mulw,PVN_MULW)(long double complex *const c, const long double complex *const a, const long double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_wmul,PVN_WMUL)((long double*)c, (long double*)c + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1);
}

void PVN_FABI(pvn_divw,PVN_DIVW)(long double complex *const c, const long double complex *const a, const long double complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_wdiv,PVN_WDIV)((long double*)c, (long double*)c + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1);
}

void PVN_FABI(pvn_fmaw,PVN_FMAW)(long double complex *const d, const long double complex *const a, const long double complex *const b, const long double complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_FABI(pvn_wfma,PVN_WFMA)((long double*)d, (long double*)d + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1, (const long double*)c, (const long double*)c + 1);
}

void PVN_FABI(pvn_fmmaw,PVN_FMMAW)(long double complex *const e, const long double complex *const a, const long double complex *const b, const long double complex *const c, const long double complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_ASSERT(e);
  PVN_FABI(pvn_wfmma,PVN_WFMMA)((long double*)e, (long double*)e + 1, (const long double*)a, (const long double*)a + 1, (const long double*)b, (const long double*)b + 1, (const long double*)c, (const long double*)c + 1, (const long double*)d, (const long double*)d + 1);
}
#ifdef PVN_QUADMATH
void PVN_FABI(pvn_muly,PVN_MULY)(_Float128 complex *const c, const _Float128 complex *const a, const _Float128 complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_ymul,PVN_YMUL)((_Float128*)c, (_Float128*)c + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1);
}

void PVN_FABI(pvn_divy,PVN_DIVY)(_Float128 complex *const c, const _Float128 complex *const a, const _Float128 complex *const b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_FABI(pvn_ydiv,PVN_YDIV)((_Float128*)c, (_Float128*)c + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1);
}

void PVN_FABI(pvn_fmay,PVN_FMAY)(_Float128 complex *const d, const _Float128 complex *const a, const _Float128 complex *const b, const _Float128 complex *const c)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_FABI(pvn_yfma,PVN_YFMA)((_Float128*)d, (_Float128*)d + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1, (const _Float128*)c, (const _Float128*)c + 1);
}

void PVN_FABI(pvn_fmmay,PVN_FMMAY)(_Float128 complex *const e, const _Float128 complex *const a, const _Float128 complex *const b, const _Float128 complex *const c, const _Float128 complex *const d)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  PVN_ASSERT(c);
  PVN_ASSERT(d);
  PVN_ASSERT(e);
  PVN_FABI(pvn_yfmma,PVN_YFMMA)((_Float128*)e, (_Float128*)e + 1, (const _Float128*)a, (const _Float128*)a + 1, (const _Float128*)b, (const _Float128*)b + 1, (const _Float128*)c, (const _Float128*)c + 1, (const _Float128*)d, (const _Float128*)d + 1);
}
#else /* !PVN_QUADMATH */
void PVN_FABI(pvn_muly,PVN_MULY)(long double complex *const c, const long double complex *const a, const long double complex *const b)
{
  PVN_FABI(pvn_mulw,PVN_MULW)(c, a, b);
}

void PVN_FABI(pvn_divy,PVN_DIVY)(long double complex *const c, const long double complex *const a, const long double complex *const b)
{
  PVN_FABI(pvn_divw,PVN_DIVW)(c, a, b);
}

void PVN_FABI(pvn_fmay,PVN_FMAY)(long double complex *const d, const long double complex *const a, const long double complex *const b, const long double complex *const c)
{
  PVN_FABI(pvn_fmaw,PVN_FMAW)(d, a, b, c);
}

void PVN_FABI(pvn_fmmay,PVN_FMMAY)(long double complex *const e, const long double complex *const a, const long double complex *const b, const long double complex *const c, const long double complex *const d)
{
  PVN_FABI(pvn_fmmaw,PVN_FMMAW)(e, a, b, c, d);
}
#endif /* ?PVN_QUADMATH */
#endif /* ?ifx */
#endif /* ?PVN_TEST */
