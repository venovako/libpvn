#ifndef __STDC_WANT_LIB_EXT1__
#define __STDC_WANT_LIB_EXT1__ 1
#endif /* !__STDC_WANT_LIB_EXT1__ */
#include <stdlib.h>
#include <search.h>
#include "pvn_ext.h"
#include "qsort_r.h"

typedef struct {
  int (*c)(const void*, const void*, void*);
  void *t;
} orig_cmp_r;

static int win_cmp_r(void *t, const void *a, const void *b)
{
  const orig_cmp_r *const o = (const orig_cmp_r*)t;
  return (o ? (o->c)(a, b, o->t) : 0);
}

void qsort_r(void *base, size_t nel, size_t width, int (*compar)(const void*, const void*, void*), void *thunk)
{
  orig_cmp_r o;
  o.c = compar;
  o.t = thunk;
  (void)qsort_s(base, nel, width, win_cmp_r, thunk);
}
