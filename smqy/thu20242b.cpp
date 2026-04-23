#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
   struct poker {
      char t, p;
   };

   int n;
   std::cin >> n;
   std::vector<poker> v(n);
   for (int i = 0; i < n; i++) {
      std::cin >> v[i].t >> v[i].p;
   }

   auto lb = [&](int x) { return x & -x; };

   auto cnt1 = [&](int st) {
      int ans = 1;
      while (st -= lb(st))
         ans++;
      return ans;
   };

   std::vector<int> point(256);
   point['2'] = 2;
   point['3'] = 3;
   point['4'] = 4;
   point['5'] = 5;
   point['6'] = 6;
   point['7'] = 7;
   point['8'] = 8;
   point['9'] = 9;
   point['X'] = 10;
   point['J'] = 11;
   point['Q'] = 12;
   point['K'] = 13;
   point['A'] = 14;

   std::vector<int> reward(256);
   reward['2'] = 2;
   reward['3'] = 3;
   reward['4'] = 4;
   reward['5'] = 5;
   reward['6'] = 6;
   reward['7'] = 7;
   reward['8'] = 8;
   reward['9'] = 9;
   reward['X'] = 10;
   reward['J'] = 10;
   reward['Q'] = 10;
   reward['K'] = 10;
   reward['A'] = 11;

   auto sort_by_type = [&](std::vector<poker> &tar) {
      std::ranges::sort(tar, [&](poker l, poker r) { return l.t == r.t ? point[l.p] < point[r.p] : l.t < r.t; });
   };

   auto sort_by_point = [&](std::vector<poker> &tar) {
      std::ranges::sort(
         tar, [&](poker l, poker r) { return point[l.p] == point[r.p] ? l.t < r.t : point[l.p] < point[r.p]; });
   };

   auto tonghuashun = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 5)
         return 0;

      sort_by_point(tar);

      char type = tar[0].t;
      for (auto [t, p] : tar)
         if (type != t)
            return 0;

      for (int i = 0; i < 4; i++)
         if (point[tar[i].p] != point[tar[i + 1].p] - 1)
            return 0;

      int ret = 100;
      for (auto [t, p] : tar)
         ret += reward[p];
      return ret * 8;
   };

   auto sitiao = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 4)
         return 0;
      sort_by_point(tar);
      if (tar[0].p == tar[3].p)
         return (60 + reward[tar[0].p] * 4) * 7;
      else
         return 0;
   };

   auto hulu = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 5)
         return 0;
      sort_by_point(tar);
      if ((tar[0].p == tar[1].p && tar[1].p == tar[2].p && tar[3].p == tar[4].p) ||
          (tar[0].p == tar[1].p && tar[2].p == tar[3].p && tar[3].p == tar[4].p)) {
         int ret = 40;
         for (auto [t, p] : tar)
            ret += reward[p];
         return ret * 4;
      }
      return 0;
   };

   auto tonghua = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 5)
         return 0;
      sort_by_type(tar);
      if (tar[0].t == tar[4].t) {
         int ret = 35;
         for (auto [t, p] : tar)
            ret += reward[p];
         return ret * 4;
      }
      return 0;
   };

   auto shunzi = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 5)
         return 0;
      sort_by_point(tar);
      for (int i = 0; i < 4; i++)
         if (point[tar[i].p] != point[tar[i + 1].p] - 1)
            return 0;
      int ret = 30;
      for (auto [t, p] : tar)
         ret += reward[p];
      return ret * 4;
   };

   auto santiao = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 3)
         return 0;
      sort_by_point(tar);
      if (tar[0].p == tar[2].p)
         return (30 + reward[tar[0].p] * 3) * 3;
      else
         return 0;
   };

   auto liangdui = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 4)
         return 0;
      sort_by_point(tar);
      if (tar[0].p == tar[1].p && tar[2].p == tar[3].p) {
         int ret = 20;
         for (auto [t, p] : tar)
            ret += reward[p];
         return ret * 2;
      } else
         return 0;
   };

   auto duizi = [&](std::vector<poker> &tar) -> int {
      if (tar.size() != 2)
         return 0;
      if (tar[0].p == tar[1].p)
         return (10 + reward[tar[0].p] * 2) * 2;
      else
         return 0;
   };

   auto gaopai = [&](std::vector<poker> &tar) -> int {
      sort_by_point(tar);
      return 5 + reward[tar.back().p];
   };

   int ans = 0;
   for (int st = 1; st < (1 << n); st++) {
      if (cnt1(st) > 5)
         continue;

      std::vector<poker> cur;
      for (int i = 0; i < n; i++)
         if ((1 << i) & st)
            cur.push_back(v[i]);

      ans = std::max(ans, tonghuashun(cur));
      ans = std::max(ans, sitiao(cur));
      ans = std::max(ans, hulu(cur));
      ans = std::max(ans, tonghua(cur));
      ans = std::max(ans, shunzi(cur));
      ans = std::max(ans, santiao(cur));
      ans = std::max(ans, liangdui(cur));
      ans = std::max(ans, duizi(cur));
      ans = std::max(ans, gaopai(cur));
   }
   std::cout << ans << std::endl;
}
