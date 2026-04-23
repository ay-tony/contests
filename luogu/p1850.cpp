#include <algorithm>
#include <iostream>
#include <print>
#include <vector>

int main() {
   int n, m, v, e;
   std::cin >> n >> m >> v >> e;
   std::vector<int> c(n + 1), d(n + 1);
   std::vector<double> k(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> c[i];
   for (int i = 1; i <= n; i++)
      std::cin >> d[i];
   for (int i = 1; i <= n; i++)
      std::cin >> k[i];
   std::vector<std::vector<int>> edge(v + 1, std::vector<int>(v + 1));
   for (int i = 1; i <= v; i++)
      for (int j = 1; j <= v; j++)
         if (i == j)
            edge[i][j] = 0;
         else
            edge[i][j] = 0xffffff;
   for (int i = 1; i <= e; i++) {
      int a, b, w;
      std::cin >> a >> b >> w;
      edge[a][b] = std::min(edge[a][b], w);
      edge[b][a] = std::min(edge[b][a], w);
   }

   for (int o = 1; o <= v; o++)
      for (int i = 1; i <= v; i++)
         for (int j = 1; j <= v; j++)
            edge[i][j] = std::min(edge[i][j], edge[i][o] + edge[o][j]);

   std::vector<std::vector<std::vector<double>>> dp(n + 1,
                                                    std::vector<std::vector<double>>(m + 1, std::vector<double>(2)));

   for (auto &row : dp)
      for (auto &elem : row)
         elem[0] = elem[1] = 1e9;
   dp[1][0][0] = 0;
   if (m >= 1)
      dp[1][1][1] = 0;

   for (int i = 2; i <= n; i++) {
      dp[i][0][0] = dp[i - 1][0][0] + (double)edge[c[i - 1]][c[i]];
      for (int j = 1; j <= m; j++) {
         dp[i][j][0] = std::min(dp[i - 1][j][0] + (double)edge[c[i - 1]][c[i]],
                                dp[i - 1][j][1] + k[i - 1] * (double)edge[d[i - 1]][c[i]] +
                                   (1 - k[i - 1]) * (double)edge[c[i - 1]][c[i]]);
         dp[i][j][1] = std::min(
            dp[i - 1][j - 1][0] + k[i] * (double)edge[c[i - 1]][d[i]] + (1 - k[i]) * (double)edge[c[i - 1]][c[i]],
            dp[i - 1][j - 1][1] +
               k[i] * (k[i - 1] * (double)edge[d[i - 1]][d[i]] + (1 - k[i - 1]) * (double)edge[c[i - 1]][d[i]]) +
               (1 - k[i]) * (k[i - 1] * (double)edge[d[i - 1]][c[i]] + (1 - k[i - 1]) * (double)edge[c[i - 1]][c[i]]));
      }
   }

   double ans = 1e9;
   for (int i = 0; i <= m; i++)
      ans = std::min({ans, dp[n][i][0], dp[n][i][1]});
   std::println("{:.2f}", ans);

   return 0;
}
