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
    void *lo;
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

static inline pvn_lds_t *pvn_lds_push_ptr(const pvn_lds_t *const sp, void *const ptr)
{
  pvn_lds_t *const top = (pvn_lds_t*)malloc(sizeof(pvn_lds_t));
  if (top) {
    (top->lh).lo = ptr;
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

static inline pvn_lds_t *pvn_lds_pop_ptr(pvn_lds_t *const sp, void **const ptr)
{
  pvn_lds_t *top = (pvn_lds_t*)NULL;
  if (sp) {
    if (ptr)
      *ptr = (sp->lh).lo;
    top = (pvn_lds_t*)(((sp->lh).hi >> 16) << 4);
    free(sp);
  }
  else if (ptr)
    *ptr = (void*)NULL;
  return top;
}

PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_ld,PVN_LDS_PUSH_LD)(const pvn_lds_t *const sp, const long double *const ld);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_push_ptr,PVN_LDS_PUSH_PTR)(const pvn_lds_t *const sp, void **const ptr);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_ld,PVN_LDS_POP_LD)(pvn_lds_t *const sp, long double *const ld);
PVN_EXTERN_C pvn_lds_t *PVN_FABI(pvn_lds_pop_ptr,PVN_LDS_POP_PTR)(pvn_lds_t *const sp, void **const ptr);
#endif /* __x86_64__ */
#endif /* !PVN_LDS_H */
