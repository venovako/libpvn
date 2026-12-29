#include "pvn.h"

#ifdef PVN_TEST
int main(int argc, char *argv[])
{
  if (1 != argc) {
    (void)fprintf(stderr, "%s takes no arguments\n", *argv);
    return EXIT_FAILURE;
  }
  const int u = PVN_FABI(pvn_ran_open,PVN_RAN_OPEN)();
  (void)printf("open=%d\n", u);
  char s[46] = { '\0' };
  (void)printf("safe_f=%s\n", pvn_stoa(s, PVN_FABI(pvn_ran_safe_f,PVN_RAN_SAFE_F)(&u, (const int*)NULL)));
  (void)printf("safe_d=%s\n", pvn_dtoa(s, PVN_FABI(pvn_ran_safe,PVN_RAN_SAFE)(&u, (const int*)NULL)));
#if (!defined(_WIN32) || defined(_DLL))
  (void)printf("safe_l=%s\n", pvn_xtoa(s, PVN_FABI(pvn_ran_safe_l,PVN_RAN_SAFE_L)(&u, (const int*)NULL)));
  (void)printf("safe_q=%s\n", pvn_qtoa(s, PVN_FABI(pvn_ran_safe_q,PVN_RAN_SAFE_Q)(&u, (const int*)NULL)));
#endif /* !_WIN32 || _DLL */
  (void)printf("close=%d\n", PVN_FABI(pvn_ran_close,PVN_RAN_CLOSE)(&u));
  return EXIT_SUCCESS;
}
#else /* !PVN_TEST */
int PVN_FABI(pvn_ran_open,PVN_RAN_OPEN)()
{
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  return __RDRND__;
#else /* !__RDRND__ */
  return open("/dev/random", (O_RDONLY | PVN_LF64));
#endif /* ?__RDRND__ */
}

int PVN_FABI(pvn_ran_close,PVN_RAN_CLOSE)(const int *const u)
{
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  return (u ? ((*u < 0) ? -1 : 0) : -1);
#else /* !__RDRND__ */
  return (u ? close(*u) : -1);
#endif /* ?__RDRND__ */
}

int PVN_FABI(pvn_ran_16,PVN_RAN_16)(const int *const u, uint16_t *const r)
{
  PVN_ASSERT(u);
  PVN_ASSERT(r);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  return _rdrand16_step(r);
#else /* !__RDRND__ */
  return (read(*u, r, sizeof(*r)) == (ssize_t)(sizeof(*r)));
#endif /* ?__RDRND__ */
}

int PVN_FABI(pvn_ran_32,PVN_RAN_32)(const int *const u, uint32_t *const r)
{
  PVN_ASSERT(u);
  PVN_ASSERT(r);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  return _rdrand32_step(r);
#else /* !__RDRND__ */
  return (read(*u, r, sizeof(*r)) == (ssize_t)(sizeof(*r)));
#endif /* ?__RDRND__ */
}

int PVN_FABI(pvn_ran_64,PVN_RAN_64)(const int *const u, uint64_t *const r)
{
  PVN_ASSERT(u);
  PVN_ASSERT(r);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  return _rdrand64_step((unsigned long long*)r);
#else /* !__RDRND__ */
  return (read(*u, r, sizeof(*r)) == (ssize_t)(sizeof(*r)));
#endif /* ?__RDRND__ */
}

float PVN_FABI(pvn_ran_safe_f,PVN_RAN_SAFE_F)(const int *const u, const int *const p)
{
  PVN_ASSERT(u);
  const float rmin = (p ? __builtin_scalbnf(FLT_MIN, *p) : FLT_MIN);
  const float rmax = (FLT_MAX * 0.25f);
  float a = FLT_MAX, r = 0.0f;
  if (*u < 0)
    return r;
  while (!(a >= rmin) || !(a <= rmax)) {
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
    while (!_rdrand32_step((unsigned*)&r)) /**/;
    a = __builtin_fabsf(r);
#else /* !__RDRND__ */
    ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
    {
      s = read(*u, &r, sizeof(r));
    }
    if (s == (ssize_t)sizeof(r))
      a = __builtin_fabsf(r);
    else if (s < 0)
      return -0.0f;
    else /* s >= 0 */
      return 0.0f;
#endif /* ?__RDRND__ */
  }
  return r;
}

float PVN_FABI(pvn_ran_f,PVN_RAN_F)(const int *const u)
{
  PVN_ASSERT(u);
  float r = ((*u < 0) ? __builtin_nanf("") : 0.0f);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  while (!_rdrand32_step((unsigned*)&r)) /**/;
#else /* !__RDRND__ */
  ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
  {
    s = read(*u, &r, sizeof(r));
  }
  if (s != (ssize_t)sizeof(r))
    r = __builtin_nanf("");
#endif /* ?__RDRND__ */
  return r;
}

double PVN_FABI(pvn_ran_safe,PVN_RAN_SAFE)(const int *const u, const int *const p)
{
  PVN_ASSERT(u);
  const double rmin = (p ? __builtin_scalbn(DBL_MIN, *p) : DBL_MIN);
  const double rmax = (DBL_MAX * 0.25);
  double a = DBL_MAX, r = 0.0;
  if (*u < 0)
    return r;
  while (!(a >= rmin) || !(a <= rmax)) {
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
    while (!_rdrand64_step((unsigned long long*)&r)) /**/;
    a = __builtin_fabs(r);
#else /* !__RDRND__ */
    ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
    {
      s = read(*u, &r, sizeof(r));
    }
    if (s == (ssize_t)sizeof(r))
      a = __builtin_fabs(r);
    else if (s < 0)
      return -0.0;
    else /* s >= 0 */
      return 0.0;
#endif /* ?__RDRND__ */
  }
  return r;
}

double PVN_FABI(pvn_ran,PVN_RAN)(const int *const u)
{
  PVN_ASSERT(u);
  double r = ((*u < 0) ? __builtin_nan("") : 0.0);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  while (!_rdrand64_step((unsigned long long*)&r)) /**/;
#else /* !__RDRND__ */
  ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
  {
    s = read(*u, &r, sizeof(r));
  }
  if (s != (ssize_t)sizeof(r))
    r = __builtin_nan("");
#endif /* ?__RDRND__ */
  return r;
}

/* a random double within the float range */
double PVN_FABI(pvn_ran_d,PVN_RAN_D)(const int *const u)
{
  PVN_ASSERT(u);
  double s = __builtin_nan("");
  while (!isnormal(s)) {
    if (!PVN_FABI(pvn_ran_64,PVN_RAN_64)(u, (uint64_t*)&s))
      return s;
  }
  int e = 0;
  s = __builtin_frexp(s, &e);
  e = ((e - DBL_MIN_EXP) % ((FLT_MAX_EXP - FLT_MIN_EXP) + 1)) + FLT_MIN_EXP;
  return (s = __builtin_scalbn(s, e));
}

long double PVN_FABI(pvn_ran_safe_l,PVN_RAN_SAFE_L)(const int *const u, const int *const p)
{
  PVN_ASSERT(u);
  const long double rmin = (p ? __builtin_scalbnl(LDBL_MIN, *p) : LDBL_MIN);
  const long double rmax = (LDBL_MAX * 0.25L);
  long double a = LDBL_MAX, r = 0.0L;
  if (*u < 0)
    return r;
  while (!(a >= rmin) || !(a <= rmax)) {
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
    while (!_rdrand64_step((unsigned long long*)&r)) /**/;
    while (!_rdrand16_step((unsigned short*)((unsigned long long*)&r + 1))) /**/;
    a = __builtin_fabsl(r);
#else /* !__RDRND__ */
    ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
    {
#ifdef __x86_64__
      s = read(*u, &r, (size_t)10u);
#else /* !__x86_64__ */
      s = read(*u, &r, sizeof(r));
#endif /* ?__x86_64__ */
    }
#ifdef __x86_64__
    if (s == (ssize_t)10)
#else /* !__x86_64__ */
    if (s == (ssize_t)sizeof(r))
#endif /* ?__x86_64__ */
      a = __builtin_fabsl(r);
    else if (s < 0)
      return -0.0L;
    else /* s >= 0 */
      return 0.0L;
#endif /* ?__RDRND__ */
  }
  return r;
}

long double PVN_FABI(pvn_ran_l,PVN_RAN_L)(const int *const u)
{
  PVN_ASSERT(u);
  long double r = ((*u < 0) ? __builtin_nanl("") : 0.0L);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  while (!_rdrand64_step((unsigned long long*)&r)) /**/;
  while (!_rdrand16_step((unsigned short*)((unsigned long long*)&r + 1))) /**/;
#else /* !__RDRND__ */
  ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
  {
#ifdef __x86_64__
      s = read(*u, &r, (size_t)10u);
#else /* !__x86_64__ */
      s = read(*u, &r, sizeof(r));
#endif /* ?__x86_64__ */
  }
#ifdef __x86_64__
  if (s != (ssize_t)10)
#else /* !__x86_64__ */
  if (s != (ssize_t)sizeof(r))
#endif /* ?__x86_64__ */
    r = __builtin_nanl("");
#endif /* ?__RDRND__ */
  return r;
}

#ifdef PVN_QUADMATH
_Float128 PVN_FABI(pvn_ran_safe_q,PVN_RAN_SAFE_Q)(const int *const u, const int *const p)
{
  PVN_ASSERT(u);
  const _Float128 rmin = (p ? scalbnq(FLT128_MIN, *p) : FLT128_MIN);
  const _Float128 rmax = (FLT128_MAX * 0.25q);
  _Float128 a = FLT128_MAX, r = 0.0q;
  if (*u < 0)
    return r;
  while (!(a >= rmin) || !(a <= rmax)) {
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
    while (!_rdrand64_step((unsigned long long*)&r)) /**/;
    while (!_rdrand64_step((unsigned long long*)&r + 1)) /**/;
    a = fabsq(r);
#else /* !__RDRND__ */
    ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
    {
      s = read(*u, &r, sizeof(r));
    }
    if (s == (ssize_t)sizeof(r))
      a = fabsq(r);
    else if (s < 0)
      return -0.0q;
    else /* s >= 0 */
      return 0.0q;
#endif /* ?__RDRND__ */
  }
  return r;
}

_Float128 PVN_FABI(pvn_ran_q,PVN_RAN_Q)(const int *const u)
{
  PVN_ASSERT(u);
  _Float128 r = ((*u < 0) ? (0.0q / 0.0q) : 0.0q);
#if (defined(__RDRND__) && !defined(PVN_NVIDIA_COMPILER))
  while (!_rdrand64_step((unsigned long long*)&r)) /**/;
  while (!_rdrand64_step((unsigned long long*)&r + 1)) /**/;
#else /* !__RDRND__ */
  ssize_t s = 0;
#if (defined(PVN_OPENMP) && (PVN_OPENMP > 0))
#pragma omp critical
#endif /* PVN_OPENMP */
  {
    s = read(*u, &r, sizeof(r));
  }
  if (s != (ssize_t)sizeof(r))
    r = (0.0q / 0.0q);
#endif /* ?__RDRND__ */
  return r;
}
#else /* !PVN_QUADMATH */
long double PVN_FABI(pvn_ran_safe_q,PVN_RAN_SAFE_Q)(const int *const u, const int *const p)
{
  return PVN_FABI(pvn_ran_safe_l,PVN_RAN_SAFE_L)(u, p);
}

long double PVN_FABI(pvn_ran_q,PVN_RAN_Q)(const int *const u)
{
  return PVN_FABI(pvn_ran_l,PVN_RAN_L)(u);
}
#endif /* ?PVN_QUADMATH */
#endif /* ?PVN_TEST */
