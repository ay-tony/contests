#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<int> r(n + 1), fa(n + 1);
   std::vector<std::vector<int>> son(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> r[i];
   for (int i = 1; i <= n; i++)
      fa[i] = i;
   for (int i = 2; i <= n; i++) {
      int k, l;
      std::cin >> l >> k;
      fa[l] = k;
      son[k].push_back(l);
   }

   std::vector<int> dp0(n + 1), dp1(n + 1), vis(n + 1);

   auto dfs = [&](this auto &&self, int u) -> void {
      // std::cout << "dfs begin: " << u << std::endl;
      vis[u] = true;
      for (auto s : son[u])
         self(s);

      dp0[u] = 0;
      dp1[u] = r[u];

      for (auto s : son[u]) {
         dp0[u] += std::max(dp0[s], dp1[s]);
         dp1[u] += dp0[s];
      }
      // std::cout << "dfs end: " << u << ' ' << dp0[u] << ' ' << dp1[u] << std::endl;
   };

   int ans = 0;
   for (int i = 1; i <= n; i++)
      if (!vis[i]) {
         int j = i;
         while (fa[j] != j)
            j = fa[j];
         dfs(j);
         ans += std::max(dp0[j], dp1[j]);
      }

   std::cout << ans << std::endl;
   return 0;
}
