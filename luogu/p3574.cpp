#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   long long n;
   std::cin >> n;
   std::vector<long long> c(n + 1);
   for (long long i = 1; i <= n; i++)
      std::cin >> c[i];
   std::vector<std::vector<long long>> e(n + 1);
   for (long long i = 1; i < n; i++) {
      long long a, b;
      std::cin >> a >> b;
      e[a].push_back(b);
      e[b].push_back(a);
   }

   std::vector<long long> dp(n + 1), sum(n + 1);
   auto dfs = [&](this auto &&self, long long cur, long long fa) -> void {
      sum[cur] = 1;
      std::vector<long long> sons;
      for (auto son : e[cur])
         if (son != fa) {
            self(son, cur);
            sum[cur] += sum[son];
            sons.push_back(son);
         }
      std::ranges::sort(sons, [&](long long u, long long v) -> bool { return dp[u] > dp[v]; });
      long long used_time = 0;
      for (auto u : sons) {
         used_time += sum[u] * 2;
         dp[cur] = std::max(dp[cur], used_time - 1 + dp[u] - (sum[cur] - 1) * 2);
      }
      if (cur != 1)
         dp[cur] = std::max(dp[cur], c[cur] - (sum[cur] - 1) * 2);
      else
         dp[cur] = std::max(dp[cur], c[cur]);
   };

   dfs(1, 0);

   // for (long long i = 1; i <= n; i++)
   //    std::cout << i << ' ' << dp[i] << std::endl;

   std::cout << (dp[1] + (sum[1] - 1) * 2) << std::endl;
   return 0;
}
