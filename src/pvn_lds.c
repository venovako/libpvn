#include "pvn.h"

#ifdef PVN_TEST
int main(int argc, char *argv[])
{
#ifdef __x86_64__
#if (!defined(_WIN32) || defined(_DLL))
  pvn_lds_t *sp = (pvn_lds_t*)NULL;
  for (int i = 1; i < argc; ++i)
    sp = pvn_lds_push_ld(sp, pvn_atox(argv[i]));
  long double ld = __builtin_nanl("");
  char s[31] = { '\0' };
  while (sp) {
    sp = pvn_lds_pop_ld(sp, &ld);
    (void)printf("%s\n", pvn_xtoa(s, ld));
  }
#endif /* !_WIN32 || _DLL */
  (void)printf("%zu\n", sizeof(pvn_lds_t));
  return EXIT_SUCCESS;
#else /* !__x86_64__ */
  (void)fprintf(stderr, "%s can only be run on x86_64\n", *argv);
  return EXIT_FAILURE;
#endif /* ?__x86_64__ */
}
#else /* !PVN_TEST */
#ifdef __x86_64__
pvn_lds_t *PVN_FABI(pvn_lds_push_ld,PVN_LDS_PUSH_LD)(const pvn_lds_t *const sp, const long double *const ld)
{
  return (ld ? pvn_lds_push_ld(sp, *ld) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_push_ptr,PVN_LDS_PUSH_PTR)(const pvn_lds_t *const sp, void **const ptr)
{
  return (ptr ? pvn_lds_push_ptr(sp, *ptr) : (pvn_lds_t*)NULL);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_ld,PVN_LDS_POP_LD)(pvn_lds_t *const sp, long double *const ld)
{
  return pvn_lds_pop_ld(sp, ld);
}

pvn_lds_t *PVN_FABI(pvn_lds_pop_ptr,PVN_LDS_POP_PTR)(pvn_lds_t *const sp, void **const ptr)
{
  return pvn_lds_pop_ptr(sp, ptr);
}
#endif /* __x86_64__ */
#endif /* ?PVN_TEST */
