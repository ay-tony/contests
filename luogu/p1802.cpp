#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n, x;
   std::cin >> n >> x;

   std::vector<int> lose(n + 1), win(n + 1), use(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> lose[i] >> win[i] >> use[i];

   std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(x + 1));
   for (int i = 1; i <= n; i++)
      for (int j = 0; j <= x; j++)
         if (j - use[i] >= 0)
            dp[i][j] =
               std::max(dp[i - 1][j] + lose[i], dp[i - 1][j - use[i]] + win[i]);
         else
            dp[i][j] = dp[i - 1][j] + lose[i];

   std::cout << (5 * dp[n][x]) << std::endl;

   return 0;
}
