#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<std::vector<int>> e(n + 1);
   for (int i = 1; i < n; i++) {
      int u, v;
      std::cin >> u >> v;
      e[u].push_back(v);
      e[v].push_back(u);
   }

   int ans = 0;
   std::vector<int> dep1(n + 1), dep2(n + 1);
   auto dfs = [&](this auto &&self, int cur, int fa) -> void {
      for (auto son : e[cur])
         if (son != fa) {
            self(son, cur);

            std::vector<int> tmp{dep1[cur], dep2[cur], dep1[son] + 1};
            std::ranges::sort(tmp);
            dep1[cur] = tmp[2];
            dep2[cur] = tmp[1];
         }
      ans = std::max(ans, dep1[cur] + dep2[cur]);
   };

   dfs(1, 0);
   std::cout << ans << std::endl;
   return 0;
}
