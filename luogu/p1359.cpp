#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;

   std::vector<std::vector<int>> r(n + 1, std::vector<int>(n + 1));
   for (int i = 1; i < n; i++)
      for (int j = i + 1; j <= n; j++)
         std::cin >> r[i][j];

   std::vector<int> dp(n + 1, 1e9);
   dp[1] = 0;
   for (int i = 2; i <= n; i++)
      for (int j = 1; j < i; j++)
         dp[i] = std::min(dp[i], dp[j] + r[j][i]);

   std::cout << dp[n] << std::endl;

   return 0;
}
