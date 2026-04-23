#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<std::vector<int>> e(n + 1);
   for (int i = 1; i < n; i++) {
      int a, b;
      std::cin >> a >> b;
      e[a].push_back(b);
      e[b].push_back(a);
   }

   int tar_node = 0, tar_num = 0xffffff;
   std::vector<int> sum(n + 1);

   auto dfs = [&](this auto &&self, int cur, int fa) -> void {
      int nmax = 0;
      sum[cur] = 1;
      for (auto son : e[cur])
         if (son != fa) {
            self(son, cur);
            nmax = std::max(nmax, sum[son]);
            sum[cur] += sum[son];
         }
      nmax = std::max(nmax, n - sum[cur]);
      if (nmax < tar_num || (nmax == tar_num && cur < tar_node)) {
         tar_num = nmax;
         tar_node = cur;
      }
   };

   dfs(1, 0);

   std::vector<int> sum2(n + 1);
   auto dfs2 = [&](this auto &&self, int cur, int fa) -> int {
      int dis = 0;
      sum2[cur] = 1;
      for (auto son : e[cur])
         if (son != fa) {
            dis += self(son, cur) + sum2[son];
            sum2[cur] += sum2[son];
         }
      return dis;
   };

   std::cout << tar_node << ' ' << dfs2(tar_node, 0) << std::endl;

   return 0;
}
