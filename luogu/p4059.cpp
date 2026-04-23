#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   std::string v1, v2;
   std::cin >> v1 >> v2;

   std::vector<std::vector<int>> d(4, std::vector<int>(4));
   for (auto &r : d)
      for (auto &c : r)
         std::cin >> c;

   int a, b;
   std::cin >> a >> b;

   size_t n = v1.length(), m = v2.length();

   v1 = ' ' + v1;
   v2 = ' ' + v2;

   auto get_sim = [&](char x, char y) -> int {
      std::map<char, int> mp;
      mp['A'] = 0;
      mp['T'] = 1;
      mp['G'] = 2;
      mp['C'] = 3;
      return d[mp[x]][mp[y]];
   };

   std::vector<std::vector<std::vector<int>>> dp(
      n + 1, std::vector<std::vector<int>>(m + 1, std::vector<int>(3, -1e9)));

   dp[0][0][0] = 0;

   for (int j = 1; j <= m; j++)
      dp[0][j][2] = std::max(std::max({dp[0][j - 1][0], dp[0][j - 1][1]}) - a,
                             dp[0][j - 1][2] - b);
   for (int i = 1; i <= n; i++)
      dp[i][0][1] = std::max(std::max({dp[i - 1][0][0], dp[i - 1][0][2]}) - a,
                             dp[i - 1][0][1] - b);

   for (int i = 1; i <= n; i++)
      for (int j = 1; j <= m; j++) {
         dp[i][j][0] = std::max({dp[i - 1][j - 1][0], dp[i - 1][j - 1][1],
                                 dp[i - 1][j - 1][2]}) +
                       get_sim(v1[i], v2[j]);
         dp[i][j][1] =
            std::max(std::max({dp[i - 1][j][0], dp[i - 1][j][2]}) - a,
                     dp[i - 1][j][1] - b);
         dp[i][j][2] =
            std::max(std::max({dp[i][j - 1][0], dp[i][j - 1][1]}) - a,
                     dp[i][j - 1][2] - b);
      }

   // for (auto &r : dp) {
   //    for (auto &c : r)
   //       std::cout << c[0] << ',' << c[1] << ',' << c[2] << ' ';
   //    std::cout << std::endl;
   // }

   std::cout << std::max({dp[n][m][0], dp[n][m][1], dp[n][m][2]}) << std::endl;

   return 0;
}
