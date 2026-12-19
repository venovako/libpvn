#ifndef QSORT_R_H
#define QSORT_R_H

PVN_EXTERN_C void qsort_r(void *base, size_t nel, size_t width, void *thunk, int (*compar)(void*, const void*, const void*));

#endif /* !QSORT_R_H */
