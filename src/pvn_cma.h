#ifndef PVN_CMA_H
#define PVN_CMA_H

#ifndef PVN_H
#error pvn_cma.h not intended for direct inclusion
#endif /* !PVN_H */

/* C = A * B */
/* rounding to nearest-even is assumed */
/* the componentwise relative error should be bounded by ≈2ε */

static inline void pvn_cmul(float *const cr, float *const ci, const float ar, const float ai, const float br, const float bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  float x;
  int t;
  *ci = -ai;
  *cr = PVN_FABI(pvn_sdet,PVN_SDET)(&ar, &ai, &bi, &br, &x, &t);
  *ci = PVN_FABI(pvn_sdet,PVN_SDET)(&ar,  ci, &br, &bi, &x, &t);
}

/* C = A / B */
/* rounding to nearest-even is assumed */
/* the componentwise relative error should be bounded
   (barring overflow or underflow of the results) */

static inline void pvn_cdiv(float *const cr, float *const ci, const float ar, const float ai, const float br, const float bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  float xd, xn;
  int td, tn;
  *ci = -bi;
  *cr = PVN_FABI(pvn_sdet,PVN_SDET)(&br,  ci, &bi, &br, &xd, &td);
  *cr = PVN_FABI(pvn_sdet,PVN_SDET)(&ar, &ai,  ci, &br, &xn, &tn);
  *cr = __builtin_scalbnf((xn / xd), (tn - td));
  *ci = PVN_FABI(pvn_sdet,PVN_SDET)(&ai, &ar, &bi, &br, &xn, &tn);
  *ci = __builtin_scalbnf((xn / xd), (tn - td));
}

/* D = A * B + C */
/* rounding to nearest-even is assumed */
/* not correctly rounded, but unwarranted overflow should be avoided */

static inline float pvn_xtpyf(float x, int t, const float y)
{
  if (t >= FLT_MAX_EXP) {
    x = __builtin_scalbnf(x, t - FLT_MAX_EXP + 1);
    t = FLT_MAX_EXP - 1;
  }
  return __builtin_fmaf(__builtin_scalbnf(1.0f, t), x, y);
}

static inline void pvn_cfma(float *const dr, float *const di, const float ar, const float ai, const float br, const float bi, const float cr, const float ci)
{
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  float x;
  int t;
  *di = -ai;
  *dr = PVN_FABI(pvn_sdet,PVN_SDET)(&ar, &ai, &bi, &br, &x, &t);
  *dr = pvn_xtpyf(x, t, cr);
  *di = PVN_FABI(pvn_sdet,PVN_SDET)(&ar,  di, &br, &bi, &x, &t);
  *di = pvn_xtpyf(x, t, ci);
}

/* E = A * B + C * D */
/* rounding to nearest-even is assumed */
/* not correctly rounded, but unwarranted overflow should be avoided */

static inline float pvn_wspxtf(const float w, const int s, const float x, const int t)
{
  return ((s >= t) ? __builtin_scalbnf(__builtin_fmaf(__builtin_scalbnf(1.0f, t - s), x, w), s) : __builtin_scalbnf(__builtin_fmaf(__builtin_scalbnf(1.0f, s - t), w, x), t));
}

static inline void pvn_cfmma(float *const er, float *const ei, const float ar, const float ai, const float br, const float bi, const float cr, const float ci, const float dr, const float di)
{
  PVN_ASSERT(er);
  PVN_ASSERT(ei);
  float w, x;
  int s, t;
  *er = -ai;
  *ei = -ci;
  *er = PVN_FABI(pvn_sdet,PVN_SDET)(&ar,  er, &br, &bi, &w, &s);
  *ei = PVN_FABI(pvn_sdet,PVN_SDET)(&cr,  ei, &dr, &di, &x, &t);
  *ei = pvn_wspxtf(w, s, x, t);
  *er = PVN_FABI(pvn_sdet,PVN_SDET)(&ar, &ai, &bi, &br, &w, &s);
  *er = PVN_FABI(pvn_sdet,PVN_SDET)(&cr, &ci, &di, &dr, &x, &t);
  *er = pvn_wspxtf(w, s, x, t);
}

static inline void pvn_zmul(double *const cr, double *const ci, const double ar, const double ai, const double br, const double bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  double x;
  int t;
  *ci = -ai;
  *cr = PVN_FABI(pvn_ddet,PVN_DDET)(&ar, &ai, &bi, &br, &x, &t);
  *ci = PVN_FABI(pvn_ddet,PVN_DDET)(&ar,  ci, &br, &bi, &x, &t);
}

static inline void pvn_zdiv(double *const cr, double *const ci, const double ar, const double ai, const double br, const double bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  double xd, xn;
  int td, tn;
  *ci = -bi;
  *cr = PVN_FABI(pvn_ddet,PVN_DDET)(&br,  ci, &bi, &br, &xd, &td);
  *cr = PVN_FABI(pvn_ddet,PVN_DDET)(&ar, &ai,  ci, &br, &xn, &tn);
  *cr = __builtin_scalbn((xn / xd), (tn - td));
  *ci = PVN_FABI(pvn_ddet,PVN_DDET)(&ai, &ar, &bi, &br, &xn, &tn);
  *ci = __builtin_scalbn((xn / xd), (tn - td));
}

static inline double pvn_xtpy(double x, int t, const double y)
{
  if (t >= DBL_MAX_EXP) {
    x = __builtin_scalbn(x, t - DBL_MAX_EXP + 1);
    t = DBL_MAX_EXP - 1;
  }
  return __builtin_fma(__builtin_scalbn(1.0, t), x, y);
}

static inline void pvn_zfma(double *const dr, double *const di, const double ar, const double ai, const double br, const double bi, const double cr, const double ci)
{
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  double x;
  int t;
  *di = -ai;
  *dr = PVN_FABI(pvn_ddet,PVN_DDET)(&ar, &ai, &bi, &br, &x, &t);
  *dr = pvn_xtpy(x, t, cr);
  *di = PVN_FABI(pvn_ddet,PVN_DDET)(&ar,  di, &br, &bi, &x, &t);
  *di = pvn_xtpy(x, t, ci);
}

static inline double pvn_wspxt(const double w, const int s, const double x, const int t)
{
  return ((s >= t) ? __builtin_scalbn(__builtin_fma(__builtin_scalbn(1.0, t - s), x, w), s) : __builtin_scalbn(__builtin_fma(__builtin_scalbn(1.0, s - t), w, x), t));
}

static inline void pvn_zfmma(double *const er, double *const ei, const double ar, const double ai, const double br, const double bi, const double cr, const double ci, const double dr, const double di)
{
  PVN_ASSERT(er);
  PVN_ASSERT(ei);
  double w, x;
  int s, t;
  *er = -ai;
  *ei = -ci;
  *er = PVN_FABI(pvn_ddet,PVN_DDET)(&ar,  er, &br, &bi, &w, &s);
  *ei = PVN_FABI(pvn_ddet,PVN_DDET)(&cr,  ei, &dr, &di, &x, &t);
  *ei = pvn_wspxt(w, s, x, t);
  *er = PVN_FABI(pvn_ddet,PVN_DDET)(&ar, &ai, &bi, &br, &w, &s);
  *er = PVN_FABI(pvn_ddet,PVN_DDET)(&cr, &ci, &di, &dr, &x, &t);
  *er = pvn_wspxt(w, s, x, t);
}

static inline void pvn_wmul(long double *const cr, long double *const ci, const long double ar, const long double ai, const long double br, const long double bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  long double x;
  int t;
  *ci = -ai;
  *cr = PVN_FABI(pvn_xdet,PVN_XDET)(&ar, &ai, &bi, &br, &x, &t);
  *ci = PVN_FABI(pvn_xdet,PVN_XDET)(&ar,  ci, &br, &bi, &x, &t);
}

static inline void pvn_wdiv(long double *const cr, long double *const ci, const long double ar, const long double ai, const long double br, const long double bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  long double xd, xn;
  int td, tn;
  *ci = -bi;
  *cr = PVN_FABI(pvn_xdet,PVN_XDET)(&br,  ci, &bi, &br, &xd, &td);
  *cr = PVN_FABI(pvn_xdet,PVN_XDET)(&ar, &ai,  ci, &br, &xn, &tn);
  *cr = __builtin_scalbnl((xn / xd), (tn - td));
  *ci = PVN_FABI(pvn_xdet,PVN_XDET)(&ai, &ar, &bi, &br, &xn, &tn);
  *ci = __builtin_scalbnl((xn / xd), (tn - td));
}

static inline long double pvn_xtpyl(long double x, int t, const long double y)
{
  if (t >= LDBL_MAX_EXP) {
    x = __builtin_scalbnl(x, t - LDBL_MAX_EXP + 1);
    t = LDBL_MAX_EXP - 1;
  }
  return __builtin_fmal(__builtin_scalbnl(1.0L, t), x, y);
}

static inline void pvn_wfma(long double *const dr, long double *const di, const long double ar, const long double ai, const long double br, const long double bi, const long double cr, const long double ci)
{
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  long double x;
  int t;
  *di = -ai;
  *dr = PVN_FABI(pvn_xdet,PVN_XDET)(&ar, &ai, &bi, &br, &x, &t);
  *dr = pvn_xtpyl(x, t, cr);
  *di = PVN_FABI(pvn_xdet,PVN_XDET)(&ar,  di, &br, &bi, &x, &t);
  *di = pvn_xtpyl(x, t, ci);
}

static inline long double pvn_wspxtl(const long double w, const int s, const long double x, const int t)
{
  return ((s >= t) ? __builtin_scalbnl(__builtin_fmal(__builtin_scalbnl(1.0L, t - s), x, w), s) : __builtin_scalbnl(__builtin_fmal(__builtin_scalbnl(1.0L, s - t), w, x), t));
}

static inline void pvn_wfmma(long double *const er, long double *const ei, const long double ar, const long double ai, const long double br, const long double bi, const long double cr, const long double ci, const long double dr, const long double di)
{
  PVN_ASSERT(er);
  PVN_ASSERT(ei);
  long double w, x;
  int s, t;
  *er = -ai;
  *ei = -ci;
  *er = PVN_FABI(pvn_xdet,PVN_XDET)(&ar,  er, &br, &bi, &w, &s);
  *ei = PVN_FABI(pvn_xdet,PVN_XDET)(&cr,  ei, &dr, &di, &x, &t);
  *ei = pvn_wspxtl(w, s, x, t);
  *er = PVN_FABI(pvn_xdet,PVN_XDET)(&ar, &ai, &bi, &br, &w, &s);
  *er = PVN_FABI(pvn_xdet,PVN_XDET)(&cr, &ci, &di, &dr, &x, &t);
  *er = pvn_wspxtl(w, s, x, t);
}

#ifdef PVN_QUADMATH
static inline void pvn_ymul(_Float128 *const cr, _Float128 *const ci, const _Float128 ar, const _Float128 ai, const _Float128 br, const _Float128 bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  _Float128 x;
  int t;
  *ci = -ai;
  *cr = PVN_FABI(pvn_qdet,PVN_QDET)(&ar, &ai, &bi, &br, &x, &t);
  *ci = PVN_FABI(pvn_qdet,PVN_QDET)(&ar,  ci, &br, &bi, &x, &t);
}

static inline void pvn_ydiv(_Float128 *const cr, _Float128 *const ci, const _Float128 ar, const _Float128 ai, const _Float128 br, const _Float128 bi)
{
  PVN_ASSERT(cr);
  PVN_ASSERT(ci);
  _Float128 xd, xn;
  int td, tn;
  *ci = -bi;
  *cr = PVN_FABI(pvn_qdet,PVN_QDET)(&br,  ci, &bi, &br, &xd, &td);
  *cr = PVN_FABI(pvn_qdet,PVN_QDET)(&ar, &ai,  ci, &br, &xn, &tn);
  *cr = scalbnq((xn / xd), (tn - td));
  *ci = PVN_FABI(pvn_qdet,PVN_QDET)(&ai, &ar, &bi, &br, &xn, &tn);
  *ci = scalbnq((xn / xd), (tn - td));
}

static inline _Float128 pvn_xtpyq(_Float128 x, int t, const _Float128 y)
{
  if (t >= FLT128_MAX_EXP) {
    x = scalbnq(x, t - FLT128_MAX_EXP + 1);
    t = FLT128_MAX_EXP - 1;
  }
  return fmaq(scalbnq(1.0q, t), x, y);
}

static inline void pvn_yfma(_Float128 *const dr, _Float128 *const di, const _Float128 ar, const _Float128 ai, const _Float128 br, const _Float128 bi, const _Float128 cr, const _Float128 ci)
{
  PVN_ASSERT(dr);
  PVN_ASSERT(di);
  _Float128 x;
  int t;
  *di = -ai;
  *dr = PVN_FABI(pvn_qdet,PVN_QDET)(&ar, &ai, &bi, &br, &x, &t);
  *dr = pvn_xtpyq(x, t, cr);
  *di = PVN_FABI(pvn_qdet,PVN_QDET)(&ar,  di, &br, &bi, &x, &t);
  *di = pvn_xtpyq(x, t, ci);
}

static inline _Float128 pvn_wspxtq(const _Float128 w, const int s, const _Float128 x, const int t)
{
  return ((s >= t) ? scalbnq(fmaq(scalbnq(1.0q, t - s), x, w), s) : scalbnq(fmaq(scalbnq(1.0q, s - t), w, x), t));
}

static inline void pvn_yfmma(_Float128 *const er, _Float128 *const ei, const _Float128 ar, const _Float128 ai, const _Float128 br, const _Float128 bi, const _Float128 cr, const _Float128 ci, const _Float128 dr, const _Float128 di)
{
  PVN_ASSERT(er);
  PVN_ASSERT(ei);
  _Float128 w, x;
  int s, t;
  *er = -ai;
  *ei = -ci;
  *er = PVN_FABI(pvn_qdet,PVN_QDET)(&ar,  er, &br, &bi, &w, &s);
  *ei = PVN_FABI(pvn_qdet,PVN_QDET)(&cr,  ei, &dr, &di, &x, &t);
  *ei = pvn_wspxtq(w, s, x, t);
  *er = PVN_FABI(pvn_qdet,PVN_QDET)(&ar, &ai, &bi, &br, &w, &s);
  *er = PVN_FABI(pvn_qdet,PVN_QDET)(&cr, &ci, &di, &dr, &x, &t);
  *er = pvn_wspxtq(w, s, x, t);
}
#else /* !PVN_QUADMATH */
static inline void pvn_ymul(long double *const cr, long double *const ci, const long double ar, const long double ai, const long double br, const long double bi)
{
  pvn_wmul(cr, ci, ar, ai, br, bi);
}

static inline void pvn_ydiv(long double *const cr, long double *const ci, const long double ar, const long double ai, const long double br, const long double bi)
{
  pvn_wdiv(cr, ci, ar, ai, br, bi);
}

static inline void pvn_yfma(long double *const dr, long double *const di, const long double ar, const long double ai, const long double br, const long double bi, const long double cr, const long double ci)
{
  pvn_wfma(dr, di, ar, ai, br, bi, cr, ci);
}

static inline void pvn_yfmma(long double *const er, long double *const ei, const long double ar, const long double ai, const long double br, const long double bi, const long double cr, const long double ci, const long double dr, const long double di)
{
  pvn_wfmma(er, ei, ar, ai, br, bi, cr, ci, dr, di);
}
#endif /* ?PVN_QUADMATH */

PVN_EXTERN_C void PVN_FABI(pvn_cmul,PVN_CMUL)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_cdiv,PVN_CDIV)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_cfma,PVN_CFMA)(float *const dr, float *const di, const float *const ar, const float *const ai, const float *const br, const float *const bi, const float *const cr, const float *const ci);
PVN_EXTERN_C void PVN_FABI(pvn_cfmma,PVN_CFMMA)(float *const er, float *const ei, const float *const ar, const float *const ai, const float *const br, const float *const bi, const float *const cr, const float *const ci, const float *const dr, const float *const di);

PVN_EXTERN_C void PVN_FABI(pvn_zmul,PVN_ZMUL)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_zdiv,PVN_ZDIV)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_zfma,PVN_ZFMA)(double *const dr, double *const di, const double *const ar, const double *const ai, const double *const br, const double *const bi, const double *const cr, const double *const ci);
PVN_EXTERN_C void PVN_FABI(pvn_zfmma,PVN_ZFMMA)(double *const er, double *const ei, const double *const ar, const double *const ai, const double *const br, const double *const bi, const double *const cr, const double *const ci, const double *const dr, const double *const di);

PVN_EXTERN_C void PVN_FABI(pvn_wmul,PVN_WMUL)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_wdiv,PVN_WDIV)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_wfma,PVN_WFMA)(long double *const dr, long double *const di, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci);
PVN_EXTERN_C void PVN_FABI(pvn_wfmma,PVN_WFMMA)(long double *const er, long double *const ei, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci, const long double *const dr, const long double *const di);
#ifdef PVN_QUADMATH
PVN_EXTERN_C void PVN_FABI(pvn_ymul,PVN_YMUL)(_Float128 *const cr, _Float128 *const ci, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_ydiv,PVN_YDIV)(_Float128 *const cr, _Float128 *const ci, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_yfma,PVN_YFMA)(_Float128 *const dr, _Float128 *const di, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi, const _Float128 *const cr, const _Float128 *const ci);
PVN_EXTERN_C void PVN_FABI(pvn_yfmma,PVN_YFMMA)(_Float128 *const er, _Float128 *const ei, const _Float128 *const ar, const _Float128 *const ai, const _Float128 *const br, const _Float128 *const bi, const _Float128 *const cr, const _Float128 *const ci, const _Float128 *const dr, const _Float128 *const di);
#else /* !PVN_QUADMATH */
PVN_EXTERN_C void PVN_FABI(pvn_ymul,PVN_YMUL)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_ydiv,PVN_YDIV)(long double *const cr, long double *const ci, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_yfma,PVN_YFMA)(long double *const dr, long double *const di, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci);
PVN_EXTERN_C void PVN_FABI(pvn_yfmma,PVN_YFMMA)(long double *const er, long double *const ei, const long double *const ar, const long double *const ai, const long double *const br, const long double *const bi, const long double *const cr, const long double *const ci, const long double *const dr, const long double *const di);
#endif /* ?PVN_QUADMATH */

#ifdef __AVX512F__
PVN_EXTERN_C void PVN_FABI(pvn_zmulc,PVN_ZMULC)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_zdivc,PVN_ZDIVC)(float *const cr, float *const ci, const float *const ar, const float *const ai, const float *const br, const float *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_zmulz,PVN_ZMULZ)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi);
PVN_EXTERN_C void PVN_FABI(pvn_zdivz,PVN_ZDIVZ)(double *const cr, double *const ci, const double *const ar, const double *const ai, const double *const br, const double *const bi);
#endif /* __AVX512F__ */

#if (defined(__GNUC__) && !defined(PVN_INTEL_COMPILER))
PVN_EXTERN_C PVN_COMPLEX_T(float) PVN_FABI(pvn_mulc,PVN_MULC)(const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(float) PVN_FABI(pvn_divc,PVN_DIVC)(const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(float) PVN_FABI(pvn_fmac,PVN_FMAC)(const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b, const PVN_COMPLEX_T(float) *const c);
PVN_EXTERN_C PVN_COMPLEX_T(float) PVN_FABI(pvn_fmmac,PVN_FMMAC)(const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b, const PVN_COMPLEX_T(float) *const c, const PVN_COMPLEX_T(float) *const d);

PVN_EXTERN_C PVN_COMPLEX_T(double) PVN_FABI(pvn_mulz,PVN_MULZ)(const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(double) PVN_FABI(pvn_divz,PVN_DIVZ)(const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(double) PVN_FABI(pvn_fmaz,PVN_FMAZ)(const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b, const PVN_COMPLEX_T(double) *const c);
PVN_EXTERN_C PVN_COMPLEX_T(double) PVN_FABI(pvn_fmmaz,PVN_FMMAZ)(const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b, const PVN_COMPLEX_T(double) *const c, const PVN_COMPLEX_T(double) *const d);

PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_mulw,PVN_MULW)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_divw,PVN_DIVW)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_fmaw,PVN_FMAW)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c);
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_fmmaw,PVN_FMMAW)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const d);
#ifdef PVN_QUADMATH
PVN_EXTERN_C PVN_COMPLEX_T(_Float128) PVN_FABI(pvn_muly,PVN_MULY)(const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(_Float128) PVN_FABI(pvn_divy,PVN_DIVY)(const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(_Float128) PVN_FABI(pvn_fmay,PVN_FMAY)(const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b, const PVN_COMPLEX_T(_Float128) *const c);
PVN_EXTERN_C PVN_COMPLEX_T(_Float128) PVN_FABI(pvn_fmmay,PVN_FMMAY)(const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b, const PVN_COMPLEX_T(_Float128) *const c, const PVN_COMPLEX_T(_Float128) *const d);
#else /* !PVN_QUADMATH */
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_muly,PVN_MULY)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_divy,PVN_DIVY)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_fmay,PVN_FMAY)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c);
PVN_EXTERN_C PVN_COMPLEX_T(long double) PVN_FABI(pvn_fmmay,PVN_FMMAY)(const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const d);
#endif /* ?PVN_QUADMATH */
#else /* ifx */
PVN_EXTERN_C void PVN_FABI(pvn_mulc,PVN_MULC)(PVN_COMPLEX_T(float) *const c, const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_divc,PVN_DIVC)(PVN_COMPLEX_T(float) *const c, const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_fmac,PVN_FMAC)(PVN_COMPLEX_T(float) *const d, const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b, const PVN_COMPLEX_T(float) *const c);
PVN_EXTERN_C void PVN_FABI(pvn_fmmac,PVN_FMMAC)(PVN_COMPLEX_T(float) *const e, const PVN_COMPLEX_T(float) *const a, const PVN_COMPLEX_T(float) *const b, const PVN_COMPLEX_T(float) *const c, const PVN_COMPLEX_T(float) *const d);

PVN_EXTERN_C void PVN_FABI(pvn_mulz,PVN_MULZ)(PVN_COMPLEX_T(double) *const c, const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_divz,PVN_DIVZ)(PVN_COMPLEX_T(double) *const c, const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_fmaz,PVN_FMAZ)(PVN_COMPLEX_T(double) *const d, const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b, const PVN_COMPLEX_T(double) *const c);
PVN_EXTERN_C void PVN_FABI(pvn_fmmaz,PVN_FMMAZ)(PVN_COMPLEX_T(double) *const e, const PVN_COMPLEX_T(double) *const a, const PVN_COMPLEX_T(double) *const b, const PVN_COMPLEX_T(double) *const c, const PVN_COMPLEX_T(double) *const d);

PVN_EXTERN_C void PVN_FABI(pvn_mulw,PVN_MULW)(PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_divw,PVN_DIVW)(PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_fmaw,PVN_FMAW)(PVN_COMPLEX_T(long double) *const d, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c);
PVN_EXTERN_C void PVN_FABI(pvn_fmmaw,PVN_FMMAW)(PVN_COMPLEX_T(long double) *const e, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const d);
#ifdef PVN_QUADMATH
PVN_EXTERN_C void PVN_FABI(pvn_muly,PVN_MULY)(PVN_COMPLEX_T(_Float128) *const c, const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_divy,PVN_DIVY)(PVN_COMPLEX_T(_Float128) *const c, const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_fmay,PVN_FMAY)(PVN_COMPLEX_T(_Float128) *const d, const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b, const PVN_COMPLEX_T(_Float128) *const c);
PVN_EXTERN_C void PVN_FABI(pvn_fmmay,PVN_FMMAY)(PVN_COMPLEX_T(_Float128) *const e, const PVN_COMPLEX_T(_Float128) *const a, const PVN_COMPLEX_T(_Float128) *const b, const PVN_COMPLEX_T(_Float128) *const c, const PVN_COMPLEX_T(_Float128) *const d);
#else /* !PVN_QUADMATH */
PVN_EXTERN_C void PVN_FABI(pvn_muly,PVN_MULY)(PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_divy,PVN_DIVY)(PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b);
PVN_EXTERN_C void PVN_FABI(pvn_fmay,PVN_FMAY)(PVN_COMPLEX_T(long double) *const d, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c);
PVN_EXTERN_C void PVN_FABI(pvn_fmmay,PVN_FMMAY)(PVN_COMPLEX_T(long double) *const e, const PVN_COMPLEX_T(long double) *const a, const PVN_COMPLEX_T(long double) *const b, const PVN_COMPLEX_T(long double) *const c, const PVN_COMPLEX_T(long double) *const d);
#endif /* ?PVN_QUADMATH */
#endif /* ?ifx */
#endif /* !PVN_CMA_H */
