#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[])
{
#ifndef __has_c_attribute
  return EXIT_FAILURE;
#else /* __has_c_attribute */
#if (__has_c_attribute(deprecated))
  (void)printf("[[deprecated]]\n");
#endif /* deprecated */
#if (__has_c_attribute(fallthrough))
  (void)printf("[[fallthrough]]\n");
#endif /* fallthrough */
#if (__has_c_attribute(maybe_unused))
  (void)printf("[[maybe_unused]]\n");
#endif /* maybe_unused */
#if (__has_c_attribute(nodiscard))
  (void)printf("[[nodiscard]]\n");
#endif /* nodiscard */
#if (__has_c_attribute(noreturn))
  (void)printf("[[noreturn]]\n");
#endif /* noreturn */
#if (__has_c_attribute(unsequenced))
  (void)printf("[[unsequenced]]\n");
#endif /* unsequenced */
#if (__has_c_attribute(reproducible))
  (void)printf("[[reproducible]]\n");
#endif /* reproducible */
  return EXIT_SUCCESS;
#endif /* ?__has_c_attribute */
}
