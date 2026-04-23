#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;
   std::vector<int> a(n * 2 + 1);
   for (auto &v : a)
      std::cin >> v;
   for (int i = 0; i < n; i++)
      a[n + i] = a[i];
   a[n * 2] = a[0];

   std::vector<std::vector<int>> dp(n * 2, std::vector<int>(n + 1));
   for (int l = 2; l <= n; l++)
      for (int i = 0; i + l - 1 < n * 2; i++)
         for (int j = i; j < i + l - 1; j++) {
            dp[i][l] = std::max(dp[i][l], dp[i][j - i + 1] +
                                             dp[j + 1][i + l - 1 - j - 1 + 1] +
                                             a[i] * a[j + 1] * a[i + l]);
         }

   int ans = 0;
   for (int i = 0; i + n - 1 < n * 2; i++)
      ans = std::max(ans, dp[i][n]);

   std::cout << ans << std::endl;

   return 0;
}
