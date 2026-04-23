// 斜率优化 dp
// 期望得分 70pts
// 如果在较大数据点下 WA，也可能是式子推错了，联系我检查式子

#include <deque>
#include <iostream>
#include <stack>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<double> c(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> c[i];

   struct edge {
      int v;
      double r, p;
   };
   std::vector<std::vector<edge>> tree(n + 1);

   for (int i = 1; i < n; i++) {
      int u, v;
      double r, p;
      std::cin >> u >> v >> r >> p;
      tree[u].push_back({v, r, p});
      tree[v].push_back({u, r, p});
   }

   std::vector<double> dp(n + 1, 1e11), es(n + 1), es2(n + 1);
   std::vector<int> s;
   std::deque<int> q;
   dp[1] = c[1];

   auto slope = [&](int a, int b) -> double {
      double ax = es[a];
      double bx = es[b];
      double ay = dp[a] - es2[a] + 2 * es[a] * es[a];
      double by = dp[b] - es2[b] + 2 * es[b] * es[b];
      return 1.0 * (double)(by - ay) / (double)(bx - ax);
   };

   auto dfs = [&](auto dfs, int u, int f) -> void {
      double ex, ex2;
      for (auto [v, r, p] : tree[u])
         if (v == f) {
            ex = p * r + (1 - p) * 2 * r;
            ex2 = p * r * r + (1 - p) * 4 * r * r;
            es[u] = es[f] + ex;
            es2[u] = es2[f] + 2 * es[f] * ex + ex2;
            break;
         }

      std::stack<int> s_front, s_back;

      if (u != 1) {
         double k = 2 * es[u];

         while (q.size() >= 2) {
            int f1 = q.front();
            q.pop_front();
            int f2 = q.front();
            if (slope(f1, f2) >= k) {
               q.push_front(f1);
               break;
            } else
               s_front.push(f1);
         }

         int v = q.front();
         double esusv = es2[v] + es[u] * es[v] - es[v] * es[v];
         dp[u] = std::min(dp[u], dp[v] + c[u] + es2[u] + es2[v] - 2 * esusv);

         while (q.size() >= 2) {
            int b1 = q.back();
            q.pop_back();
            int b2 = q.back();
            if (slope(b2, b1) < slope(b1, u)) {
               q.push_back(b1);
               break;
            } else
               s_back.push(b1);
         }
      }

      q.push_back(u);

      s.push_back(u);
      for (auto [v, r, p] : tree[u])
         if (v != f)
            dfs(dfs, v, u);
      s.pop_back();

      q.pop_back();
      while (!s_front.empty()) {
         q.push_front(s_front.top());
         s_front.pop();
      }
      while (!s_back.empty()) {
         q.push_back(s_back.top());
         s_back.pop();
      }
   };

   dfs(dfs, 1, 0);

   for (int i = 1; i <= n; i++)
      std::printf("%.6f\n", dp[i]);

   return 0;
}
