#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n, q;
   std::cin >> n >> q;

   std::vector<std::pair<int, int>> sx, sy, sxpy, sxmy;
   for (int i = 0; i < n; i++) {
      int x, y;
      std::cin >> x >> y;
      sx.push_back({x, y});
      sy.push_back({x, y});
      sxpy.push_back({x, y});
      sxmy.push_back({x, y});
   }

   auto sxcmp = [&](std::pair<int, int> v1, std::pair<int, int> v2) -> bool {
      auto [x1, y1] = v1;
      auto [x2, y2] = v2;
      return x1 == x2 ? y1 < y2 : x1 < x2;
   };
   std::ranges::sort(sx, sxcmp);
   auto sycmp = [&](std::pair<int, int> v1, std::pair<int, int> v2) -> bool {
      auto [x1, y1] = v1;
      auto [x2, y2] = v2;
      return y1 == y2 ? x1 < x2 : y1 < y2;
   };
   std::ranges::sort(sy, sycmp);
   auto sxpycmp = [&](std::pair<int, int> v1, std::pair<int, int> v2) -> bool {
      auto [x1, y1] = v1;
      auto [x2, y2] = v2;
      return x1 + y1 != x2 + y2 ? x1 + y1 < x2 + y2 : (x1 == x2 ? y1 < y2 : x1 < x2);
   };
   std::ranges::sort(sxpy, sxpycmp);
   auto sxmycmp = [&](std::pair<int, int> v1, std::pair<int, int> v2) -> bool {
      auto [x1, y1] = v1;
      auto [x2, y2] = v2;
      return x1 - y1 != x2 - y2 ? x1 - y1 < x2 - y2 : (x1 == x2 ? y1 < y2 : x1 < x2);
   };
   std::ranges::sort(sxmy, sxmycmp);

   // std::cout << "sx:" << std::endl;
   // for (auto [a, b] : sx)
   //    std::cout << a << ' ' << b << std::endl;
   // std::cout << "sy:" << std::endl;
   // for (auto [a, b] : sy)
   //    std::cout << a << ' ' << b << std::endl;
   // std::cout << "sxpy:" << std::endl;
   // for (auto [a, b] : sxpy)
   //    std::cout << a << ' ' << b << std::endl;
   // std::cout << "sxmy:" << std::endl;
   // for (auto [a, b] : sxmy)
   //    std::cout << a << ' ' << b << std::endl;

   auto queryx = [&](int x, int y, int k) -> int {
      auto pl = std::ranges::lower_bound(sx.begin(), sx.end(), std::pair<int, int>(x, y - k), sxcmp);
      auto pr = std::ranges::upper_bound(sx.begin(), sx.end(), std::pair<int, int>(x, y + k), sxcmp);
      // std::cout << "queryx\n";
      // for (; pl < pr; pl++) {
      //    auto [x, y] = *pl;
      //    std::cout << x << ' ' << y << std::endl;
      // }
      return (int)(pr - pl);
   };

   auto queryy = [&](int x, int y, int k) -> int {
      auto pl = std::ranges::lower_bound(sy.begin(), sy.end(), std::pair<int, int>(x - k, y), sycmp);
      auto pr = std::ranges::upper_bound(sy.begin(), sy.end(), std::pair<int, int>(x + k, y), sycmp);
      // std::cout << "queryy\n";
      // for (; pl < pr; pl++) {
      //    auto [x, y] = *pl;
      //    std::cout << x << ' ' << y << std::endl;
      // }
      return (int)(pr - pl);
   };

   auto queryxpy = [&](int x, int y, int k) -> int {
      auto pl = std::ranges::lower_bound(sxpy.begin(), sxpy.end(), std::pair<int, int>(x - k, y + k), sxpycmp);
      auto pr = std::ranges::upper_bound(sxpy.begin(), sxpy.end(), std::pair<int, int>(x + k, y - k), sxpycmp);
      // std::cout << "queryxpy\n";
      // for (; pl < pr; pl++) {
      //    auto [x, y] = *pl;
      //    std::cout << x << ' ' << y << std::endl;
      // }
      return (int)(pr - pl);
   };

   auto queryxmy = [&](int x, int y, int k) -> int {
      auto pl = std::ranges::lower_bound(sxmy.begin(), sxmy.end(), std::pair<int, int>(x - k, y - k), sxmycmp);
      auto pr = std::ranges::upper_bound(sxmy.begin(), sxmy.end(), std::pair<int, int>(x + k, y + k), sxmycmp);
      // std::cout << "queryxmy\n";
      // for (; pl < pr; pl++) {
      //    auto [x, y] = *pl;
      //    std::cout << x << ' ' << y << std::endl;
      // }
      return (int)(pr - pl);
   };

   while (q--) {
      int a, b, k;
      std::cin >> a >> b >> k;
      // std::cout << queryx(a, b, k) << "(queryx)\n"
      //           << queryy(a, b, k) << "(queryy)\n"
      //           << queryxpy(a, b, k) << "(queryxpy)\n"
      //           << queryxmy(a, b, k) << "(queryxmy)\n"
      //           << queryx(a, b, 0) << "(endqueryx)\n";
      std::cout << (queryx(a, b, k) + queryy(a, b, k) + queryxpy(a, b, k) + queryxmy(a, b, k) - 3 * queryx(a, b, 0))
                << std::endl;
   }
   return 0;
}
