#include <complex>
#include <iostream>

int main(int argc, char* argv[])
{
  std::cout << "alignof(std::complex<float>) = " << alignof(std::complex<float>) << std::endl;
  std::cout << "alignof(std::complex<double>) = " << alignof(std::complex<double>) << std::endl;
  std::cout << "alignof(std::complex<long double>) = " << alignof(std::complex<long double>) << std::endl;
  return 0;
}
