#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int n, k;
   std::cin >> n >> k;
   std::vector<std::pair<int, int>> v(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> v[i].first >> v[i].second;

   std::ranges::sort(v, [](std::pair<int, int> l, std::pair<int, int> r) {
      return l.second == r.second ? l.first < r.first : l.second < r.second;
   });

   long long ans = -0x3f3f3f3f3f3f3f3f;
   for (int i = 1; i + k - 1 <= n; i++) {
      // std::cout << "i = " << i << std::endl;
      std::priority_queue<std::pair<int, int>> q;
      long long sum = 0;
      for (int j = i; j <= i + k - 1; j++) {
         q.push({-v[j].first, j});
         sum += v[j].first;
      }
      // std::cout << "sum = " << sum << " ans update: " << sum - (v[i + k - 1].second - v[i].second) << std::endl;
      ans = std::max(ans, sum - (v[i + k - 1].second - v[i].second));
      for (int j = i + k; j <= n; j++) {
         auto [_, topj] = q.top();
         q.pop();
         q.push({-v[j].first, j});
         sum = sum - v[topj].first + v[j].first;
         ans = std::max(ans, sum - (v[j].second - v[i].second));
      }
   }

   std::cout << ans << std::endl;
   return 0;
}
