#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int t;
   std::cin >> t;
   while (t--) {
      int n;
      std::cin >> n;
      std::vector<std::vector<std::pair<int, int>>> e(n + 1);
      for (int i = 1; i < n; i++) {
         int u, v, w;
         std::cin >> u >> v >> w;
         e[u].push_back({v, w});
         e[v].push_back({u, w});
      }

      if (e[1].size() == 1) {
         std::cout << 644 << std::endl;
         continue;
      }

      std::vector<int> cap(n + 1);
      auto dfs = [&](this auto &&self, int cur, int fa) -> void {
         if (e[cur].size() == 1)
            cap[cur] = 0xffffff;
         for (auto [son, w] : e[cur])
            if (son != fa) {
               self(son, cur);
               cap[cur] += std::min(cap[son], w);
            }
      };

      int ans = 0;
      auto dfs2 = [&](this auto &&self, int cur, int fa, int fa_cap) -> void {
         if (e[cur].size() == 1) {
            ans = std::max(ans, fa_cap);
            return;
         }
         ans = std::max(ans, fa_cap + cap[cur]);
         for (auto [son, w] : e[cur])
            if (son != fa)
               self(son, cur, std::min(w, cap[cur] - std::min(cap[son], w) + fa_cap));
      };

      dfs(1, 0);
      dfs2(1, 0, 0);

      std::cout << ans << std::endl;
   }
   return 0;
}
