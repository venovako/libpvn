#include "pvn.h"

#ifdef PVN_TEST
int main(int argc, char *argv[])
{
  if ((argc < 2) || (argc > 3)) {
    (void)fprintf(stderr, "%s n [seed]\n", *argv);
    return EXIT_FAILURE;
  }
  const ssize_t n = (ssize_t)atoll(argv[1]);
  if (!n)
    return EXIT_SUCCESS;
  if (argc == 3)
    srand((unsigned)pvn_atoz(argv[2]));
  const size_t m = (size_t)((n > (ssize_t)0) ? n : -n);
  int *const x = (int*)malloc(m * sizeof(int));
  if (!x)
    return EXIT_FAILURE;
  (void)printf("x =");
  for (size_t i = (size_t)0u; i < m; ++i) {
    x[i] = rand();
    (void)printf(" %d", x[i]);
  }
  (void)printf("\n");
  size_t *const p = pvn_sort_perm_i(n, x);
  if (!p) {
    free(x);
    return EXIT_FAILURE;
  }
  (void)printf("X =");
  for (size_t i = (size_t)0u; i < m; ++i)
    (void)printf(" %d", x[i]);
  free(x);
  (void)printf("\np =");
  for (size_t i = (size_t)0u; i < m; ++i)
    (void)printf(" %zu", p[i]);
  free(p);
  (void)printf("\n");
  return EXIT_SUCCESS;
}
#else /* !PVN_TEST */
#ifdef xi_t
#error xi_t already defined
#else /* !xi_t */
#define xi_t(T,t) \
typedef struct {  \
  T x;            \
  size_t ix;      \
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
xi_t(long double,L);
#ifdef PVN_QUADMATH
xi_t(_Float128,q);
#endif /* PVN_QUADMATH */
xi_t(void*,p);
#undef xi_t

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

#ifdef pvn_sort_perm
#error pvn_sort_perm already defined
#else /* !pvn_sort_perm */
#define pvn_sort_perm(T,t)                               \
size_t* pvn_sort_perm_##t(const ssize_t n, T *const x)   \
{                                                        \
  if (!n || !x || ((long long)n == LLONG_MIN))           \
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
    r[i].x = x[i];                                       \
    r[i].ix = i;                                         \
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
#endif /* ?pvn_sort_perm */

pvn_sort_perm(char,c)
pvn_sort_perm(short,h)
pvn_sort_perm(int,i)
pvn_sort_perm(long,l)
pvn_sort_perm(long long,ll)
pvn_sort_perm(unsigned short,uh)
pvn_sort_perm(unsigned,u)
pvn_sort_perm(unsigned long,ul)
pvn_sort_perm(unsigned long long,ull)
pvn_sort_perm(float,f)
pvn_sort_perm(double,d)
pvn_sort_perm(long double,L)
#ifdef PVN_QUADMATH
pvn_sort_perm(_Float128,q)
#endif /* PVN_QUADMATH */
pvn_sort_perm(void*,p)
#undef pvn_sort_perm

#ifdef pvn_perm
#error pvn_perm already defined
#else /* !pvn_perm */
#define pvn_perm(T,t)                                              \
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
#endif /* ?pvn_perm */

pvn_perm(char,c)
pvn_perm(short,h)
pvn_perm(int,i)
pvn_perm(long,l)
pvn_perm(long long,ll)
pvn_perm(unsigned short,uh)
pvn_perm(unsigned,u)
pvn_perm(unsigned long,ul)
pvn_perm(unsigned long long,ull)
pvn_perm(float,f)
pvn_perm(double,d)
pvn_perm(long double,L)
#ifdef PVN_QUADMATH
pvn_perm(_Float128,q)
#endif /* PVN_QUADMATH */
pvn_perm(void*,p)
#undef pvn_perm

#endif /* ?PVN_TEST */
