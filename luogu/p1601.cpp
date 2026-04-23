#include "bint.hpp"

#include <iostream>

int main() {
  std::string sa, sb;
  std::cin >> sa >> sb;
  bint_t a(sa), b(sb);
  std::cout << a + b << '\n';
  return 0;
}
