#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;

   std::vector<bool> prime(n + 1, true);

   for (int i = 2; i <= n; i++)
      for (int j = 2; j * i <= n; j++)
         prime[i * j] = false;

   std::vector<long long> dp(n + 1, 0);
   dp[0] = 1;
   for (int i = 2; i <= n; i++)
      if (prime[i]) {
         for (int j = i; j <= n; j++)
            dp[j] += dp[j - i];
      }

   std::cout << dp[n] << std::endl;

   return 0;
}
