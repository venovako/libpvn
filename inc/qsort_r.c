#ifndef __STDC_WANT_LIB_EXT1__
#define __STDC_WANT_LIB_EXT1__ 1
#endif /* !__STDC_WANT_LIB_EXT1__ */
#include <stdlib.h>
#include <search.h>
#include "pvn_ext.h"
#include "qsort_r.h"

void qsort_r(void *base, size_t nel, size_t width, void *thunk, int (*compar)(void*, const void*, const void*))
{
  (void)qsort_s(base, nel, width, compar, thunk);
}
