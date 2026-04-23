#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;
   std::vector<int> a(n);
   for (auto &v : a)
      std::cin >> v;

   int ans = 0;

   std::vector<std::vector<int>> dp(n, std::vector<int>(n + 1));
   for (int i = 0; i < n; i++) {
      dp[i][1] = a[i];
      ans = std::max(ans, a[i]);
   }

   for (int l = 2; l <= n; l++)
      for (int i = 0; i + l - 1 < n; i++)
         for (int j = i; j < i + l - 1; j++) {
            if (dp[i][j - i + 1] == dp[j + 1][i + l - 1 - j - 1 + 1] &&
                dp[i][j - i + 1] != 0)
               dp[i][l] = std::max(dp[i][l], dp[i][j - i + 1] + 1);
            ans = std::max(ans, dp[i][l]);
         }

   std::cout << ans << std::endl;

   return 0;
}
