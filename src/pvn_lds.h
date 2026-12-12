#ifndef PVN_LDS_H
#define PVN_LDS_H

#ifndef PVN_H
#error pvn_lds.h not intended for direct inclusion
#endif /* !PVN_H */

#ifdef __x86_64__
/* assumes sign-extended 52-bit addresses and 16-byte-aligned 80-bit long double */

typedef union {
  long double ld;
  struct {
    union {
      unsigned long long u;
      long long l;
      double d;
      void *p;
    } lo;
    intptr_t hi;
  } lh;
} pvn_lds_t;

static inline pvn_lds_t *pvn_lds_push_ld(const pvn_lds_t *const sp, const long double ld)
{
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    top->ld = ld;
    (top->lh).hi &= (intptr_t)0x000000000000FFFFll;
    (top->lh).hi |= (((intptr_t)sp >> 4) << 16);
  }
  return top;
}

static inline pvn_lds_t *pvn_lds_push_ull(const pvn_lds_t *const sp, const unsigned long long ull)
{
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    (top->lh).lo.u = ull;
    (top->lh).hi = (((intptr_t)sp >> 4) << 16);
  }
  return top;
}

static inline pvn_lds_t *pvn_lds_push_ll(const pvn_lds_t *const sp, const long long ll)
{
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    (top->lh).lo.l = ll;
    (top->lh).hi = (((intptr_t)sp >> 4) << 16);
  }
  return top;
}

static inline pvn_lds_t *pvn_lds_push_d(const pvn_lds_t *const sp, const double d)
{
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    (top->lh).lo.d = d;
    (top->lh).hi = (((intptr_t)sp >> 4) << 16);
  }
  return top;
}

static inline pvn_lds_t *pvn_lds_push_ptr(const pvn_lds_t *const sp, void *const ptr)
{
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    (top->lh).lo.p = ptr;
    (top->lh).hi = (((intptr_t)sp >> 4) << 16);
  }
  return top;
}

static inline pvn_lds_t *pvn_lds_pop_ld(pvn_lds_t *const sp, long double *const ld)
{
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (sp) {
    if (ld)
      *ld = sp->ld;
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  else if (ld)
    *ld = __builtin_nanl("");
  return top;
}

static inline pvn_lds_t *pvn_lds_pop_ull(pvn_lds_t *const sp, unsigned long long *const ull)
{
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (sp) {
    if (ull)
      *ull = (sp->lh).lo.u;
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  else if (ull)
    *ull = 0ull;
  return top;
}

static inline pvn_lds_t *pvn_lds_pop_ll(pvn_lds_t *const sp, long long *const ll)
{
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (sp) {
    if (ll)
      *ll = (sp->lh).lo.l;
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  else if (ll)
    *ll = 0ll;
  return top;
}

static inline pvn_lds_t *pvn_lds_pop_d(pvn_lds_t *const sp, double *const d)
{
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (sp) {
    if (d)
      *d = (sp->lh).lo.d;
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  else if (d)
    *d = __builtin_nan("");
  return top;
}

static inline pvn_lds_t *pvn_lds_pop_ptr(pvn_lds_t *const sp, void **const ptr)
{
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (sp) {
    if (ptr)
      *ptr = (sp->lh).lo.p;
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  else if (ptr)
    *ptr = (void*)NULL;
  return top;
}

PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_ld,PVN_LDS_PUSH_LD)(const pvn_lds_t *const sp, const long double *const ld);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_ull,PVN_LDS_PUSH_ULL)(const pvn_lds_t *const sp, const unsigned long long *const ull);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_ll,PVN_LDS_PUSH_LL)(const pvn_lds_t *const sp, const long long *const ll);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_d,PVN_LDS_PUSH_D)(const pvn_lds_t *const sp, const double *const d);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_ptr,PVN_LDS_PUSH_PTR)(const pvn_lds_t *const sp, void *const *const ptr);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_str,PVN_LDS_PUSH_STR)(const pvn_lds_t *const sp, const char *const str, const PVN_STRLENF l_1);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_ld,PVN_LDS_POP_LD)(pvn_lds_t *const sp, long double *const ld);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_ull,PVN_LDS_POP_ULL)(pvn_lds_t *const sp, unsigned long long *const ull);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_ll,PVN_LDS_POP_LL)(pvn_lds_t *const sp, long long *const ll);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_d,PVN_LDS_POP_D)(pvn_lds_t *const sp, double *const d);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_ptr,PVN_LDS_POP_PTR)(pvn_lds_t *const sp, void **const ptr);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_str,PVN_LDS_POP_STR)(pvn_lds_t *const sp, char *const str, const PVN_STRLENF l_1);
#endif /* __x86_64__ */
#endif /* !PVN_LDS_H */
