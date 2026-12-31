#include "pvn.h"

int main(int argc, char* argv[])
{
  if (argc > 1) {
    (void)fprintf(stderr, "%s takes no arguments\n", *argv);
    return EXIT_FAILURE;
  }
  (void)printf("This C++ (%luL) program has been successfully linked with libpvn.\n", __cplusplus);
  return EXIT_SUCCESS;
}
