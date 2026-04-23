#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   std::string s;
   std::cin >> s;

   auto len = s.length();
   std::vector<std::vector<int>> dp(len + 1, std::vector<int>(len + 1, 1e9));

   s = ' ' + s;

   if (len == 0 || len == 1)
      std::cout << 0 << std::endl;
   else {
      for (int i = 1; i <= len; i++)
         dp[i][1] = 0;
      for (int i = 1; i + 1 <= len; i++)
         dp[i][2] = s[i] != s[i + 1];

      for (int l = 3; l <= len; l++)
         for (int i = 1; i + l - 1 <= len; i++)
            dp[i][l] = std::min({dp[i + 1][l - 2] + (s[i] != s[i + l - 1]) * 2,
                                 dp[i + 1][l - 1] + 1, dp[i][l - 1] + 1});

      std::cout << dp[1][len] << std::endl;
   }

   return 0;
}
