#include "pvn.h"

#ifdef PVN_TEST
int main(int argc, char *argv[])
{
  if (1 != argc) {
    (void)fprintf(stderr, "%s\n", *argv);
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
#else /* !PVN_TEST */
typedef
#ifdef __x86_64__
union {
  long double ld;
  struct {
    unsigned long long lo;
    unsigned long long hi;
  } lh;
}
#else /* !__x86_64__ */
struct {
  long double ld;
  struct {
#if (!defined(__APPLE__) && !defined(_WIN32))
    unsigned long long lo;
#endif /* !__APPLE__ && !_WIN32 */
    unsigned long long hi;
  } lh;
}
#endif /* ?__x86_64__ */
xi;

static int cmp_xi_asc(const void *a, const void *b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  if (a == b)
    return 0;
  if (*(const long double*)a < *(const long double*)b)
    return -1;
  if (*(const long double*)a > *(const long double*)b)
    return 1;
  if (*(const long double*)a == *(const long double*)b)
    return 0;
  /* move the NaNs to the tail */
  int sa = isnan(*(const long double*)a);
  int sb = isnan(*(const long double*)b);
  if (!sa && sb)
    return -1;
  if (sa && !sb)
    return 1;
  /* -NaN < +NaN here */
  sa = signbit(*(const long double*)a);
  sb = signbit(*(const long double*)b);
  if (sa && !sb)
    return -1;
  if (!sa && sb)
    return 1;
  if (a < b)
    return -1;
  if (a > b)
    return 1;
  return 0;
}

static int cmp_xi_dsc(const void *a, const void *b)
{
  PVN_ASSERT(a);
  PVN_ASSERT(b);
  if (a == b)
    return 0;
  if (*(const long double*)a < *(const long double*)b)
    return 1;
  if (*(const long double*)a > *(const long double*)b)
    return -1;
  if (*(const long double*)a == *(const long double*)b)
    return 0;
  /* move the NaNs to the head */
  int sa = isnan(*(const long double*)a);
  int sb = isnan(*(const long double*)b);
  if (!sa && sb)
    return 1;
  if (sa && !sb)
    return -1;
  /* -NaN > +NaN here */
  sa = signbit(*(const long double*)a);
  sb = signbit(*(const long double*)b);
  if (sa && !sb)
    return 1;
  if (!sa && sb)
    return -1;
  if (a < b)
    return 1;
  if (a > b)
    return -1;
  return 0;
}

#ifdef xi_set_hi
#error xi_set_hi already defined
#else /* !xi_set_hi */
#ifdef __x86_64__
#define xi_set_hi                              \
  r[i].lh.hi &= 0x000000000000FFFFull;         \
  r[i].lh.hi |= ((unsigned long long)i << 16u)
#else /* !__x86_64__ */
#if (!defined(__APPLE__) && !defined(_WIN32))
#define xi_set_hi                              \
  r[i].lh.lo = 0ull;                           \
  r[i].lh.hi = (unsigned long long)i
#else /* !__APPLE__ && !_WIN32 */
#define xi_set_hi r[i].lh.hi = (unsigned long long)i
#endif /* ?!(__APPLE__ || _WIN32) */
#endif /* ?__x86_64__ */
#endif /* ?_xi_set_hi */

#ifdef xi_get_hi
#error xi_get_hi already defined
#else /* !xi_get_hi */
#ifdef __x86_64__
#define xi_get_hi s[i] = (size_t)(r[i].lh.hi >> 16u)
#else /* !__x86_64__ */
#define xi_get_hi s[i] = (size_t)(r[i].lh.hi)
#endif /* ?__x86_64__ */
#endif /* ?_xi_set_hi */

#ifdef PVN_SORT_PERM
#error PVN_SORT_PERM already defined
#else /* !PVN_SORT_PERM */
#define PVN_SORT_PERM(T,t)                               \
size_t* pvn_sort_perm_##t(const ssize_t n, T *const p)   \
{                                                        \
  if (!n || !p)                                          \
    return (size_t*)NULL;                                \
  const size_t m = (size_t)((n > (ssize_t)0) ? n : -n);  \
  size_t *const s = (size_t*)malloc(m * sizeof(size_t)); \
  if (!s)                                                \
    return s;                                            \
  xi *const r = (xi*)malloc(m * sizeof(xi));             \
  if (!r) {                                              \
    free(s);                                             \
    return (size_t*)NULL;                                \
  }                                                      \
  for (size_t i = (size_t)0u; i < m; ++i) {              \
    r[i].ld = (long double)(p[i]);                       \
    xi_set_hi;                                           \
  }                                                      \
  int (*const c)(const void*, const void*) =             \
    ((n > (ssize_t)0) ? cmp_xi_asc : cmp_xi_dsc);        \
  PVN_SORT(r, m, sizeof(xi), c);                         \
  for (size_t i = (size_t)0u; i < m; ++i)                \
    xi_get_hi;                                           \
  for (size_t i = (size_t)0u; i < m; ++i)                \
    ((T*)r)[i] = p[s[i]];                                \
  for (size_t i = (size_t)0u; i < m; ++i)                \
    p[i] = ((T*)r)[i];                                   \
  free(r);                                               \
  return s;                                              \
}
#endif /* ?PVN_SORT_PERM */

PVN_SORT_PERM(int,i)
PVN_SORT_PERM(long,l)
PVN_SORT_PERM(long long,ll)
PVN_SORT_PERM(unsigned,u)
PVN_SORT_PERM(unsigned long,ul)
PVN_SORT_PERM(unsigned long long,ull)
PVN_SORT_PERM(size_t,z)
PVN_SORT_PERM(float,f)
PVN_SORT_PERM(double,d)
PVN_SORT_PERM(long double,L)
#ifdef PVN_QUADMATH
PVN_SORT_PERM(_Float128,q)
#endif /* PVN_QUADMATH */

#undef PVN_SORT_PERM
#undef xi_get_hi
#undef xi_set_hi

#endif /* ?PVN_TEST */
