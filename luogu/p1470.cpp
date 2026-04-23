#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   std::vector<std::string> p;
   std::string s;
   while (true) {
      std::string tmp;
      std::cin >> tmp;
      if (tmp[0] == '.')
         break;
      p.push_back(tmp);
   }

   s = ' ';
   std::string tmp;
   while (std::cin >> tmp)
      s += tmp;

   auto n = s.length();
   std::vector<bool> dp(n + 1);
   dp[0] = true;

   for (int i = 1; i <= n; i++)
      for (auto &pi : p)
         if (i >= pi.length() - 1 &&
             s.substr(i - pi.length() + 1, pi.length()) == pi)
            dp[i] = dp[i] || dp[i - pi.length()];

   int ans = 0;
   for (int i = 1; i <= n; i++)
      if (dp[i])
         ans = i;

   std::cout << ans << std::endl;

   return 0;
}
