#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   constexpr long long P = 1000007;

   int n, m;
   std::cin >> n >> m;
   std::vector<int> a(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> a[i];

   std::vector<std::vector<long long>> dp(m + 1, std::vector<long long>(n + 1));
   dp[0][0] = 1;

   for (int i = 0; i <= m; i++)
      for (int j = 1; j <= n; j++)
         for (int k = 0; k <= std::min(i, a[j]); k++)
            dp[i][j] = (dp[i][j] + dp[i - k][j - 1]) % P;

   std::cout << dp[m][n] << std::endl;

   return 0;
}
