#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;
   std::vector<int> s(n + 1), f(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> s[i] >> f[i];

   const int DMAX = n * 1000 + 1;
   std::vector<std::vector<long long>> dp(
      2, std::vector<long long>(DMAX * 2 + 1, -1e9));
   dp[0][DMAX] = 0;

   for (int i = 1; i <= n; i++)
      for (int j = 0; j <= DMAX * 2; j++)
         if (j - DMAX - s[i] >= -DMAX && j - DMAX - s[i] <= DMAX)
            dp[i % 2][j] =
               std::max(dp[(i - 1) % 2][j], dp[(i - 1) % 2][j - s[i]] + f[i]);

   long long ans = 0;
   for (int i = DMAX; i <= DMAX * 2; i++)
      if (dp[n % 2][i] >= 0)
         ans = std::max(ans, i - DMAX + dp[n % 2][i]);

   std::cout << ans << std::endl;

   return 0;
}
