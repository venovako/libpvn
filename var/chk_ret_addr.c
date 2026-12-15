#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

static void* f(const int l)
{
  void *p = NULL;
  switch (l) {
  case 0:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(0u))));
    break;
  case 1:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(1u))));
    break;
  case 2:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(2u))));
    break;
  case 3:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(3u))));
    break;
  case 4:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(4u))));
    break;
  case 5:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(5u))));
    break;
  case 6:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(6u))));
    break;
  case 7:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(7u))));
    break;
  case 8:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(8u))));
    break;
  case 9:
    (void)printf("%p\n", (p = __builtin_extract_return_addr(__builtin_return_address(9u))));
    break;
  }
  return p;
}

int main(int argc, char *argv[])
{
  if (argc != 2) {
    (void)fprintf(stderr, "%s level\n", *argv);
    return EXIT_FAILURE;
  }
  Dl_info info;
  void *const p = f(atoi(argv[1]));
  const char *const w = ((p && dladdr(p, &info)) ? info.dli_sname : (const char*)NULL);
  if (w)
    (void)printf("%s\n", w);
  return EXIT_SUCCESS;
}
