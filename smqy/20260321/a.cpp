#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   auto gcd = [&](this auto &&gcd, int a, int b) {
      if (b == 0)
         return a;
      return gcd(b, a % b);
   };

   int t;
   std::cin >> t;
   while (t--) {
      int n;
      std::cin >> n;

      std::vector<std::tuple<int, int, int>> v;
      for (int i = 1; i <= n; i++) {
         std::vector<int> vv(3);
         std::cin >> vv[0] >> vv[1] >> vv[2];
         std::ranges::sort(vv);
         int g = gcd(vv[0], gcd(vv[1], vv[2]));
         v.push_back({vv[0] / g, vv[1] / g, vv[2] / g});
      }
      // for (auto [a, b, c] : v)
      //    std::cout << a << ' ' << b << ' ' << c << std::endl;
      std::ranges::sort(v);

      auto [a0, b0, c0] = v[0];
      int ans = 0;
      std::vector<std::tuple<int, int, int, int>> vp{{a0, b0, c0, 1}};
      for (int i = 1; i < n; i++) {
         auto &[_, _, _, cnt] = vp.back();
         if (v[i] == v[i - 1]) {
            cnt++;
         } else {
            // std::cout << "cnt: " << cnt << std::endl;
            ans += cnt * (cnt - 1) / 2;
            auto [a, b, c] = v[i];
            vp.push_back({a, b, c, 1});
         }
      }
      auto &[_, _, _, cnt] = vp.back();
      ans += cnt * (cnt - 1) / 2;

      std::cout << ans << std::endl;
   }
   return 0;
}
