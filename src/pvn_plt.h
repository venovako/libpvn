#ifndef PVN_PLT_H
#define PVN_PLT_H

#ifndef PVN_H
#error pvn_plt.h not intended for direct inclusion
#endif /* !PVN_H */

#ifdef pvn_cmp_asc
#error pvn_cmp_asc already defined
#else /* !pvn_cmp_asc */
#define pvn_cmp_asc(T,t) PVN_EXTERN_C int pvn_cmp_asc_##t(const void *a, const void *b)
#endif /* ?pvn_cmp_asc */

pvn_cmp_asc(char,c);
pvn_cmp_asc(short,h);
pvn_cmp_asc(int,i);
pvn_cmp_asc(long,l);
pvn_cmp_asc(long long,ll);
pvn_cmp_asc(unsigned short,uh);
pvn_cmp_asc(unsigned,u);
pvn_cmp_asc(unsigned long,ul);
pvn_cmp_asc(unsigned long long,ull);
pvn_cmp_asc(float,f);
pvn_cmp_asc(double,d);
pvn_cmp_asc(long double,L);
#ifdef PVN_QUADMATH
pvn_cmp_asc(_Float128,q);
#endif /* PVN_QUADMATH */
pvn_cmp_asc(void*,p);
#undef pvn_cmp_asc

#ifdef pvn_cmp_dsc
#error pvn_cmp_dsc already defined
#else /* !pvn_cmp_dsc */
#define pvn_cmp_dsc(T,t) PVN_EXTERN_C int pvn_cmp_dsc_##t(const void *a, const void *b)
#endif /* ?pvn_cmp_dsc */

pvn_cmp_dsc(char,c);
pvn_cmp_dsc(short,h);
pvn_cmp_dsc(int,i);
pvn_cmp_dsc(long,l);
pvn_cmp_dsc(long long,ll);
pvn_cmp_dsc(unsigned short,uh);
pvn_cmp_dsc(unsigned,u);
pvn_cmp_dsc(unsigned long,ul);
pvn_cmp_dsc(unsigned long long,ull);
pvn_cmp_dsc(float,f);
pvn_cmp_dsc(double,d);
pvn_cmp_dsc(long double,L);
#ifdef PVN_QUADMATH
pvn_cmp_dsc(_Float128,q);
#endif /* PVN_QUADMATH */
pvn_cmp_dsc(void*,p);
#undef pvn_cmp_dsc

#ifdef PVN_SORT_PERM
#error PVN_SORT_PERM already defined
#else /* !PVN_SORT_PERM */
#define PVN_SORT_PERM(T,t) PVN_EXTERN_C size_t* pvn_sort_perm_##t(const ssize_t n, T *const x)
#endif /* ?PVN_SORT_PERM */

PVN_SORT_PERM(char,c);
PVN_SORT_PERM(short,h);
PVN_SORT_PERM(int,i);
PVN_SORT_PERM(long,l);
PVN_SORT_PERM(long long,ll);
PVN_SORT_PERM(unsigned short,uh);
PVN_SORT_PERM(unsigned,u);
PVN_SORT_PERM(unsigned long,ul);
PVN_SORT_PERM(unsigned long long,ull);
PVN_SORT_PERM(float,f);
PVN_SORT_PERM(double,d);
PVN_SORT_PERM(long double,L);
#ifdef PVN_QUADMATH
PVN_SORT_PERM(_Float128,q);
#endif /* PVN_QUADMATH */
PVN_SORT_PERM(void*,p);
#undef PVN_SORT_PERM

#ifdef PVN_PERM
#error PVN_PERM already defined
#else /* !PVN_PERM */
#define PVN_PERM(T,t) PVN_EXTERN_C T* pvn_perm_##t(const size_t n, const size_t *const p, T *const x)
#endif /* ?PVN_PERM */

PVN_PERM(char,c);
PVN_PERM(short,h);
PVN_PERM(int,i);
PVN_PERM(long,l);
PVN_PERM(long long,ll);
PVN_PERM(unsigned short,uh);
PVN_PERM(unsigned,u);
PVN_PERM(unsigned long,ul);
PVN_PERM(unsigned long long,ull);
PVN_PERM(float,f);
PVN_PERM(double,d);
PVN_PERM(long double,L);
#ifdef PVN_QUADMATH
PVN_PERM(_Float128,q);
#endif /* PVN_QUADMATH */
PVN_PERM(void*,p);
#undef PVN_PERM

#endif /* !PVN_PLT_H */
