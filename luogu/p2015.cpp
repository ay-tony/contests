#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n, q;
   std::cin >> n >> q;
   std::vector<std::vector<std::pair<int, int>>> e(n + 1);
   for (int i = 1; i < n; i++) {
      int u, v, w;
      std::cin >> u >> v >> w;
      e[u].push_back({v, w});
      e[v].push_back({u, w});
   }

   std::vector<std::vector<int>> dp(n + 1, std::vector<int>(q + 1));

   auto dfs = [&](this auto &&self, int cur, int fa) -> void {
      for (auto [son, w] : e[cur])
         if (son != fa) {
            self(son, cur);
            std::vector pre(dp[cur]);
            for (int i = 0; i <= q; i++)
               for (int j = 1; j + i <= q; j++)
                  dp[cur][i + j] = std::max(dp[cur][i + j], dp[son][j - 1] + w + pre[i]);
         }
   };

   dfs(1, 0);

   std::cout << dp[1][q] << std::endl;
   return 0;
}
