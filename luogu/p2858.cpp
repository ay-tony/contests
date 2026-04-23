#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;
   std::vector<int> a(n);
   for (auto &v : a)
      std::cin >> v;

   std::vector<std::vector<int>> dp(n, std::vector<int>(n + 1));
   for (int i = 0; i < n; i++)
      dp[i][1] = a[i] * n;
   for (int l = 2; l <= n; l++)
      for (int i = 0; i + l - 1 < n; i++)
         dp[i][l] = std::max(dp[i][l - 1] + a[i + l - 1] * (n - l + 1),
                             dp[i + 1][l - 1] + a[i] * (n - l + 1));

   std::cout << dp[0][n] << std::endl;

   return 0;
}
