#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

int main() {
   int n, m;
   std::cin >> m >> n;

   std::map<int, std::vector<std::pair<int, int>>> obj;
   for (int i = 1; i <= n; i++) {
      int a, b, c;
      std::cin >> a >> b >> c;
      obj[c].push_back({a, b});
   }

   std::vector<int> dp(m + 1);
   for (auto &[_, v] : obj)
      for (int i = m; i >= 0; i--)
         for (auto &[a, b] : v)
            if (i - a >= 0)
               dp[i] = std::max(dp[i], dp[i - a] + b);

   std::cout << *std::max_element(dp.begin(), dp.end()) << std::endl;
   return 0;
}
