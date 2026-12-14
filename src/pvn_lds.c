#include "pvn.h"

#ifdef PVN_TEST
int main(int argc, char *argv[])
{
#ifdef __x86_64__
  pvn_lds_t *sp = (pvn_lds_t*)NULL;
  char s[31] = { '\0' };
#if (!defined(_WIN32) || defined(_DLL))
  for (int i = 1; i < argc; ++i)
    sp = pvn_lds_push_ld(sp, pvn_atox(argv[i]));
  long double ld = __builtin_nanl("");
  while (sp) {
    sp = pvn_lds_pop_ld(sp, &ld);
    (void)printf("%s\n", pvn_xtoa(s, ld));
  }
#endif /* !_WIN32 || _DLL */
  if (!PVN_FABI(pvn_lds_pop_str,PVN_LDS_POP_STR)(PVN_FABI(pvn_lds_push_str,PVN_LDS_PUSH_STR)(sp, strcpy(s, "foobar"), 3u), s, 31u))
    (void)printf("%s\n", s);
  return EXIT_SUCCESS;
#else /* !__x86_64__ */
  (void)fprintf(stderr, "%s /%d can only be run on x86_64\n", *argv, (argc - 1));
  return EXIT_FAILURE;
#endif /* ?__x86_64__ */
}
#else /* !PVN_TEST */
#ifdef __x86_64__
static_assert(sizeof(pvn_lds_t) == sizeof(long double), "sizeof(pvn_lds_t) != sizeof(long double)");

pvn_lds_t *PVN_FABI(pvn_lds_push_ld,PVN_LDS_PUSH_LD)(const pvn_lds_t *const sp, const long double *const ld)
{
  return (ld ? pvn_lds_push_ld(sp, *ld) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_push_ull,PVN_LDS_PUSH_ULL)(const pvn_lds_t *const sp, const unsigned long long *const ull)
{
  return (ull ? pvn_lds_push_ull(sp, *ull) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_push_ll,PVN_LDS_PUSH_LL)(const pvn_lds_t *const sp, const long long *const ll)
{
  return (ll ? pvn_lds_push_ll(sp, *ll) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_push_d,PVN_LDS_PUSH_D)(const pvn_lds_t *const sp, const double *const d)
{
  return (d ? pvn_lds_push_d(sp, *d) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_push_ptr,PVN_LDS_PUSH_PTR)(const pvn_lds_t *const sp, void *const *const ptr)
{
  return (ptr ? pvn_lds_push_ptr(sp, *ptr) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_push_str,PVN_LDS_PUSH_STR)(const pvn_lds_t *const sp, const char *const str, const PVN_STRLENF l_1)
{ // push a Fortran string of at most 64k-1 chars
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    (top->lh).lo.p = (void*)NULL;
    const size_t l = (str ? (l_1 & (size_t)0x000000000000FFFFull) : (size_t)0u);
    if (l && ((top->lh).lo.p = malloc(l)))
      (void)strncpy((char*)((top->lh).lo.p), str, l);
    (top->lh).hi = ((((intptr_t)sp >> 4) << 16) | (intptr_t)l);
  }
  return top;
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_ld,PVN_LDS_POP_LD)(pvn_lds_t *const sp, long double *const ld)
{
  return pvn_lds_pop_ld(sp, ld);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_ull,PVN_LDS_POP_ULL)(pvn_lds_t *const sp, unsigned long long *const ull)
{
  return pvn_lds_pop_ull(sp, ull);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_ll,PVN_LDS_POP_LL)(pvn_lds_t *const sp, long long *const ll)
{
  return pvn_lds_pop_ll(sp, ll);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_d,PVN_LDS_POP_D)(pvn_lds_t *const sp, double *const d)
{
  return pvn_lds_pop_d(sp, d);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_ptr,PVN_LDS_POP_PTR)(pvn_lds_t *const sp, void **const ptr)
{
  return pvn_lds_pop_ptr(sp, ptr);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_str,PVN_LDS_POP_STR)(pvn_lds_t *const sp, char *const str, const PVN_STRLENF l_1)
{ // pop a Fortran string of at most 64k-1 chars
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (str)
    (void)memset((void*)str, 0, l_1);
  if (sp) {
    if ((sp->lh).lo.p) {
      const size_t l = pvn_zmin(l_1, (size_t)((sp->lh).hi & (intptr_t)0x000000000000FFFFll));
      if (str && l)
        (void)strncpy(str, (const char*)((sp->lh).lo.p), l);
      free((sp->lh).lo.p);
    }
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  return top;
}
#endif /* __x86_64__ */
#endif /* ?PVN_TEST */
