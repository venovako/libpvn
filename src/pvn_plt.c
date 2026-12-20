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
#ifdef xi_t
#error xi_t already defined
#else /* !xi_t */
#define xi_t(T,t) \
typedef struct {  \
  size_t ix;      \
  T x;            \
} xi_##t
#endif /* ?xi_t */

xi_t(char,c);
xi_t(short,h);
xi_t(int,i);
xi_t(long,l);
xi_t(long long,ll);
xi_t(unsigned short,uh);
xi_t(unsigned,u);
xi_t(unsigned long,ul);
xi_t(unsigned long long,ull);
xi_t(float,f);
xi_t(double,d);
xi_t(void*,p);
#undef xi_t

typedef struct {
  long double x;
  size_t ix;
} xi_L;
#ifdef PVN_QUADMATH
typedef struct {
  _Float128 x;
  size_t ix;
} xi_q;
#endif /* PVN_QUADMATH */

#ifdef pvn_cmp_asc
#error pvn_cmp_asc already defined
#else /* !pvn_cmp_asc */
#define pvn_cmp_asc(T,t)                          \
int pvn_cmp_asc_##t(const void *a, const void *b) \
{                                                 \
  PVN_ASSERT(a);                                  \
  PVN_ASSERT(b);                                  \
  if (a == b)                                     \
    return 0;                                     \
  if (*(const T*)a < *(const T*)b)                \
    return -1;                                    \
  if (*(const T*)a > *(const T*)b)                \
    return 1;                                     \
  if (*(const T*)a == *(const T*)b)               \
    return 0;                                     \
  const int na = !(*(const T*)a == *(const T*)a); \
  const int nb = !(*(const T*)b == *(const T*)b); \
  if (!na && nb)                                  \
    return -1;                                    \
  if (na && !nb)                                  \
    return 1;                                     \
  return 0;                                       \
}
#endif /* ?pvn_cmp_asc */

pvn_cmp_asc(float,f)
pvn_cmp_asc(double,d)
pvn_cmp_asc(long double,L)
#ifdef PVN_QUADMATH
pvn_cmp_asc(_Float128,q)
#endif /* PVN_QUADMATH */
#undef pvn_cmp_asc

#ifdef pvn_cmp_asc
#error pvn_cmp_asc already defined
#else /* !pvn_cmp_asc */
#define pvn_cmp_asc(T,t)                          \
int pvn_cmp_asc_##t(const void *a, const void *b) \
{                                                 \
  PVN_ASSERT(a);                                  \
  PVN_ASSERT(b);                                  \
  if (a == b)                                     \
    return 0;                                     \
  if (*(const T*)a < *(const T*)b)                \
    return -1;                                    \
  if (*(const T*)a > *(const T*)b)                \
    return 1;                                     \
  return 0;                                       \
}
#endif /* ?pvn_cmp_asc */

pvn_cmp_asc(char,c)
pvn_cmp_asc(short,h)
pvn_cmp_asc(int,i)
pvn_cmp_asc(long,l)
pvn_cmp_asc(long long,ll)
pvn_cmp_asc(unsigned short,uh)
pvn_cmp_asc(unsigned,u)
pvn_cmp_asc(unsigned long,ul)
pvn_cmp_asc(unsigned long long,ull)
pvn_cmp_asc(void*,p)
#undef pvn_cmp_asc

#ifdef pvn_cmp_dsc
#error pvn_cmp_dsc already defined
#else /* !pvn_cmp_dsc */
#define pvn_cmp_dsc(T,t)                          \
int pvn_cmp_dsc_##t(const void *a, const void *b) \
{                                                 \
  PVN_ASSERT(a);                                  \
  PVN_ASSERT(b);                                  \
  if (a == b)                                     \
    return 0;                                     \
  if (*(const T*)a < *(const T*)b)                \
    return 1;                                     \
  if (*(const T*)a > *(const T*)b)                \
    return -1;                                    \
  if (*(const T*)a == *(const T*)b)               \
    return 0;                                     \
  const int na = !(*(const T*)a == *(const T*)a); \
  const int nb = !(*(const T*)b == *(const T*)b); \
  if (!na && nb)                                  \
    return 1;                                     \
  if (na && !nb)                                  \
    return -1;                                    \
  return 0;                                       \
}
#endif /* ?pvn_cmp_dsc */

pvn_cmp_dsc(float,f)
pvn_cmp_dsc(double,d)
pvn_cmp_dsc(long double,L)
#ifdef PVN_QUADMATH
pvn_cmp_dsc(_Float128,q)
#endif /* PVN_QUADMATH */
#undef pvn_cmp_dsc

#ifdef pvn_cmp_dsc
#error pvn_cmp_dsc already defined
#else /* !pvn_cmp_dsc */
#define pvn_cmp_dsc(T,t)                          \
int pvn_cmp_dsc_##t(const void *a, const void *b) \
{                                                 \
  PVN_ASSERT(a);                                  \
  PVN_ASSERT(b);                                  \
  if (a == b)                                     \
    return 0;                                     \
  if (*(const T*)a < *(const T*)b)                \
    return 1;                                     \
  if (*(const T*)a > *(const T*)b)                \
    return -1;                                    \
  return 0;                                       \
}
#endif /* ?pvn_cmp_dsc */

pvn_cmp_dsc(char,c)
pvn_cmp_dsc(short,h)
pvn_cmp_dsc(int,i)
pvn_cmp_dsc(long,l)
pvn_cmp_dsc(long long,ll)
pvn_cmp_dsc(unsigned short,uh)
pvn_cmp_dsc(unsigned,u)
pvn_cmp_dsc(unsigned long,ul)
pvn_cmp_dsc(unsigned long long,ull)
pvn_cmp_dsc(void*,p)
#undef pvn_cmp_dsc

#ifdef PVN_SORT_PERM
#error PVN_SORT_PERM already defined
#else /* !PVN_SORT_PERM */
#define PVN_SORT_PERM(T,t)                               \
size_t* pvn_sort_perm_##t(const ssize_t n, T *const x)   \
{                                                        \
  if (!n || !x)                                          \
    return (size_t*)NULL;                                \
  const int a = (n > (ssize_t)0);                        \
  const size_t m = (size_t)(a ? n : -n);                 \
  size_t *const p = (size_t*)malloc(m * sizeof(size_t)); \
  if (!p)                                                \
    return p;                                            \
  xi_##t *const r = (xi_##t*)malloc(m * sizeof(xi_##t)); \
  if (!r) {                                              \
    free(p);                                             \
    return (size_t*)NULL;                                \
  }                                                      \
  for (size_t i = (size_t)0u; i < m; ++i) {              \
    r[i].ix = i;                                         \
    r[i].x = x[i];                                       \
  }                                                      \
  int (*const c)(const void*, const void*) =             \
    (a ? pvn_cmp_asc_##t : pvn_cmp_dsc_##t);             \
  PVN_SORT(r, m, sizeof(xi_##t), c);                     \
  for (size_t i = (size_t)0u; i < m; ++i)                \
    p[i] = r[i].ix;                                      \
  for (size_t i = (size_t)0u; i < m; ++i)                \
    ((T*)r)[i] = x[p[i]];                                \
  for (size_t i = (size_t)0u; i < m; ++i)                \
    x[i] = ((T*)r)[i];                                   \
  free(r);                                               \
  return p;                                              \
}
#endif /* ?PVN_SORT_PERM */

PVN_SORT_PERM(char,c)
PVN_SORT_PERM(short,h)
PVN_SORT_PERM(int,i)
PVN_SORT_PERM(long,l)
PVN_SORT_PERM(long long,ll)
PVN_SORT_PERM(unsigned short,uh)
PVN_SORT_PERM(unsigned,u)
PVN_SORT_PERM(unsigned long,ul)
PVN_SORT_PERM(unsigned long long,ull)
PVN_SORT_PERM(float,f)
PVN_SORT_PERM(double,d)
PVN_SORT_PERM(long double,L)
#ifdef PVN_QUADMATH
PVN_SORT_PERM(_Float128,q)
#endif /* PVN_QUADMATH */
PVN_SORT_PERM(void*,p)
#undef PVN_SORT_PERM

#ifdef PVN_PERM
#error PVN_PERM already defined
#else /* !PVN_PERM */
#define PVN_PERM(T,t)                                              \
T* pvn_perm_##t(const size_t n, const size_t *const p, T *const x) \
{                                                                  \
  if (!n || !p || !x)                                              \
    return (T*)NULL;                                               \
  T *const r = (T*)malloc(n * sizeof(T));                          \
  if (!r)                                                          \
    return r;                                                      \
  for (size_t i = (size_t)0u; i < n; ++i)                          \
    r[i] = x[p[i]];                                                \
  for (size_t i = (size_t)0u; i < n; ++i)                          \
    x[i] = r[i];                                                   \
  free(r);                                                         \
  return x;                                                        \
}
#endif /* ?PVN_PERM */

PVN_PERM(char,c)
PVN_PERM(short,h)
PVN_PERM(int,i)
PVN_PERM(long,l)
PVN_PERM(long long,ll)
PVN_PERM(unsigned short,uh)
PVN_PERM(unsigned,u)
PVN_PERM(unsigned long,ul)
PVN_PERM(unsigned long long,ull)
PVN_PERM(float,f)
PVN_PERM(double,d)
PVN_PERM(long double,L)
#ifdef PVN_QUADMATH
PVN_PERM(_Float128,q)
#endif /* PVN_QUADMATH */
PVN_PERM(void*,p)
#undef PVN_PERM

#endif /* ?PVN_TEST */
