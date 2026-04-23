#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<std::vector<std::pair<int, int>>> e(n + 1);
   for (int i = 1; i < n; i++) {
      int u, v, w;
      std::cin >> u >> v >> w;
      e[u].push_back({v, w});
      e[v].push_back({u, w});
   }

   int ans_num = 0xffffff;
   std::vector<int> ans_node;
   std::vector<int> dep1(n + 1), dep2(n + 1);

   auto dfs1 = [&](this auto &&self, int cur, int fa) -> void {
      for (auto [son, w] : e[cur])
         if (son != fa) {
            self(son, cur);
            std::vector<int> tmp{dep1[cur], dep2[cur], dep1[son] + w};
            std::ranges::sort(tmp);
            dep1[cur] = tmp[2];
            dep2[cur] = tmp[1];
         }
   };

   auto dfs2 = [&](this auto &&self, int cur, int fa, int fa_dis) -> void {
      for (auto [son, w] : e[cur])
         if (son != fa) {
            int son_fa_dis = fa_dis + w;
            if (dep1[son] + w == dep1[cur])
               son_fa_dis = std::max(son_fa_dis, dep2[cur] + w);
            else
               son_fa_dis = std::max(son_fa_dis, dep1[cur] + w);
            self(son, cur, son_fa_dis);
         }
      int dis = std::max(fa_dis, dep1[cur]);
      if (dis < ans_num) {
         ans_num = dis;
         ans_node.clear();
         ans_node.push_back(cur);
      } else if (dis == ans_num)
         ans_node.push_back(cur);
   };

   dfs1(1, 0);
   dfs2(1, 0, 0);

   std::ranges::sort(ans_node);
   for (auto u : ans_node)
      std::cout << u << std::endl;

   return 0;
}
