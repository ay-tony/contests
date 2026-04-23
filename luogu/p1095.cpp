#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int m, s, t;
   std::cin >> m >> s >> t;

   std::vector<std::vector<long long>> dp(t + 1,
                                          std::vector<long long>(21, -1e9));

   int baset = m / 10;
   int base = baset * 60;

   if (base >= s) {
      std::cout << "Yes" << std::endl;
      std::cout << ((s + 59) / 60) << std::endl;
   } else if (baset > t) {
      std::cout << "No" << std::endl;
      std::cout << (t * 60) << std::endl;
   } else {
      dp[baset][m % 10] = base;

      for (int i = baset; i < t; i++)
         for (int j = 0; j <= 20; j++) {
            dp[i + 1][j] = std::max(dp[i + 1][j], dp[i][j] + 17);
            if (j + 4 <= 20)
               dp[i + 1][j + 4] = std::max(dp[i + 1][j + 4], dp[i][j]);
            if (j - 10 >= 0)
               dp[i + 1][j - 10] = std::max(dp[i + 1][j - 10], dp[i][j] + 60);
         }

      long long smax = 0;
      for (int j = 0; j <= 20; j++)
         smax = std::max(smax, dp[t][j]);

      if (smax >= s) {
         std::cout << "Yes" << std::endl;

         bool flag = false;
         for (int i = 0; i <= t; i++) {
            for (int j = 0; j <= 20; j++)
               if (dp[i][j] >= s) {
                  std::cout << i << std::endl;
                  flag = true;
                  break;
               }
            if (flag)
               break;
         }
      } else {
         std::cout << "No" << std::endl;
         std::cout << smax << std::endl;
      }
   }

   return 0;
}
