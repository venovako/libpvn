#ifndef PVN_PLT_H
#define PVN_PLT_H

#ifndef PVN_H
#error pvn_plt.h not intended for direct inclusion
#endif /* !PVN_H */

#ifdef pvn_cmp_asc
#error pvn_cmp_asc already defined
#else /* !pvn_cmp_asc */
#define pvn_cmp_asc(T,t) PVN_EXTERN_C int pvn_cmp_asc_##t(const T *a, const T *b)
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
#if (defined(PVN_QUADMATH) && (!defined(_WIN32) || !(defined(__INTEL_CLANG_COMPILER) || defined(__INTEL_LLVM_COMPILER) || defined(__INTEL_COMPILER))))
pvn_cmp_asc(_Float128,q);
#endif /* PVN_QUADMATH && !icx.exe */
pvn_cmp_asc(void*,p);
#undef pvn_cmp_asc

#ifdef pvn_cmp_dsc
#error pvn_cmp_dsc already defined
#else /* !pvn_cmp_dsc */
#define pvn_cmp_dsc(T,t) PVN_EXTERN_C int pvn_cmp_dsc_##t(const T *a, const T *b)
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
#if (defined(PVN_QUADMATH) && (!defined(_WIN32) || !(defined(__INTEL_CLANG_COMPILER) || defined(__INTEL_LLVM_COMPILER) || defined(__INTEL_COMPILER))))
pvn_cmp_dsc(_Float128,q);
#endif /* PVN_QUADMATH && !icx.exe */
pvn_cmp_dsc(void*,p);
#undef pvn_cmp_dsc

#ifdef pvn_sort_perm
#error pvn_sort_perm already defined
#else /* !pvn_sort_perm */
#define pvn_sort_perm(T,t) PVN_EXTERN_C size_t* pvn_sort_perm_##t(const size_t n, T *const x, int (*const c)(const T*, const T*), void *const w)
#endif /* ?pvn_sort_perm */

pvn_sort_perm(char,c);
pvn_sort_perm(short,h);
pvn_sort_perm(int,i);
pvn_sort_perm(long,l);
pvn_sort_perm(long long,ll);
pvn_sort_perm(unsigned short,uh);
pvn_sort_perm(unsigned,u);
pvn_sort_perm(unsigned long,ul);
pvn_sort_perm(unsigned long long,ull);
pvn_sort_perm(float,f);
pvn_sort_perm(double,d);
pvn_sort_perm(long double,L);
#if (defined(PVN_QUADMATH) && (!defined(_WIN32) || !(defined(__INTEL_CLANG_COMPILER) || defined(__INTEL_LLVM_COMPILER) || defined(__INTEL_COMPILER))))
pvn_sort_perm(_Float128,q);
#endif /* PVN_QUADMATH && !icx.exe */
pvn_sort_perm(void*,p);
#undef pvn_sort_perm

#ifdef pvn_perm
#error pvn_perm already defined
#else /* !pvn_perm */
#define pvn_perm(T,t) PVN_EXTERN_C T* pvn_perm_##t(const size_t n, const size_t *const p, T *const x, void *const w)
#endif /* ?pvn_perm */

pvn_perm(char,c);
pvn_perm(short,h);
pvn_perm(int,i);
pvn_perm(long,l);
pvn_perm(long long,ll);
pvn_perm(unsigned short,uh);
pvn_perm(unsigned,u);
pvn_perm(unsigned long,ul);
pvn_perm(unsigned long long,ull);
pvn_perm(float,f);
pvn_perm(double,d);
pvn_perm(long double,L);
#if (defined(PVN_QUADMATH) && (!defined(_WIN32) || !(defined(__INTEL_CLANG_COMPILER) || defined(__INTEL_LLVM_COMPILER) || defined(__INTEL_COMPILER))))
pvn_perm(_Float128,q);
#endif /* PVN_QUADMATH && !icx.exe */
pvn_perm(void*,p);
#undef pvn_perm

#endif /* !PVN_PLT_H */
