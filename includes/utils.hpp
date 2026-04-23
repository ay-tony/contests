#ifndef UTILS_HPP
#define UTILS_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>

inline int gcd(int a, int b) {
   if (a == 0)
      return b;
   if (b == 0)
      return a;

   int az = __builtin_ctz(a);
   int bz = __builtin_ctz(b);
   int shift = std::min(az, bz);
   b >>= bz;

   while (a != 0) {
      a >>= az;
      int diff = b - a;
      az = __builtin_ctz(diff);
      b = std::min(a, b);
      a = std::abs(diff);
   }

   return b << shift;
}

template <std::integral T = int> T read() {
   int ch = getchar();
   T ret = 0;
   while (ch < '0' || ch > '9')
      ch = getchar();
   while (ch >= '0' && ch <= '9') {
      ret = ret * 10 + ch - '0';
      ch = getchar();
   }
   return ret;
}

template <std::integral... Args> void read(Args &...args) {
   ((args = read<std::remove_reference_t<decltype(args)>>()), ...);
}

#endif // UTILS_HPP
