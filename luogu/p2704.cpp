#include <algorithm>
#include <iostream>
#include <print>
#include <vector>

int main() {
   int n, m;
   std::cin >> n >> m;
   std::vector<int> mp(n + 1);
   for (int i = 1; i <= n; i++) {
      std::string s;
      std::cin >> s;
      int tmp = 0;
      for (int j = 0; j < m; j++)
         if (s[j] == 'H')
            tmp |= (1 << (m - j - 1));
      mp[i] = tmp;
   }
   mp[0] = (1 << m) - 1;

   auto lb = [](int x) { return x & -x; };
   auto cnt1 = [&](int x) {
      int cnt = 0;
      while (x) {
         x -= lb(x);
         cnt++;
      }
      return cnt;
   };

   std::vector<std::vector<int>> dp(2, std::vector<int>(1 << (m * 2)));
   for (int st = 0; st < (1 << m); st++)
      if ((st & (st << 2)) == 0 && (st & (st << 1)) == 0 && (st & mp[1]) == 0)
         dp[1][st] = std::max(dp[1][st], cnt1(st));

   for (int i = 2; i <= n; i++)
      for (int st = 0; st < (1 << m * 2); st++) {
         int curst = st & ((1 << m) - 1);
         int prest = (st & (((1 << m) - 1) << m)) >> m;
         if ((curst & (curst << 2)) == 0 && (curst & (curst << 1)) == 0 && (curst & mp[i]) == 0 &&
             (prest & (prest << 2)) == 0 && (prest & (prest << 1)) == 0 && (prest & mp[i - 1]) == 0 &&
             (curst & prest) == 0) {
            dp[i % 2][st] = cnt1(curst);

            for (int preprest = 0; preprest < (1 << m); preprest++)
               if ((preprest & (preprest << 2)) == 0 && (preprest & (preprest << 1)) == 0 &&
                   (preprest & mp[i - 2]) == 0 && (curst & preprest) == 0 && (prest & preprest) == 0) {
                  dp[i % 2][st] = std::max(dp[i % 2][st], dp[(i + 1) % 2][(preprest << m) | prest] + cnt1(curst));
               }
         }
      }

   std::cout << (*std::max_element(dp[n % 2].begin(), dp[n % 2].end())) << std::endl;

   return 0;
}
