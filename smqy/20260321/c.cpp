#include <algorithm>
#include <climits>
#include <iostream>
#include <map>
#include <queue>
#include <vector>

int main() {
   int n, k, m, c;
   std::cin >> n >> k >> m >> c;
   std::vector<int> a(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> a[i];
   std::vector<std::vector<int>> d(n + 1);
   for (int i = 1; i <= n; i++) {
      int _d;
      std::cin >> _d;
      int tmp;
      while (_d--) {
         std::cin >> tmp;
         d[i].push_back(tmp);
      }
   }

   if (c == 1) {
      std::vector<long long> dp(n + 1);
      std::deque<int> q{0};

      for (int i = 1; i <= n; i++) {
         while (i - q.front() > m)
            q.pop_front();
         dp[i] = dp[q.front()] + a[i];
         while (!q.empty() && dp[q.back()] >= dp[i])
            q.pop_back();
         q.push_back(i);
      }

      long long ans = LONG_LONG_MAX;
      for (int i = n - m + 1; i <= n; i++)
         ans = std::min(ans, dp[i]);
      std::cout << ans << std::endl;
   } else if (c == 2) {
      std::vector<long long> dp(n + 1, 0x3f3f3f3f3f3f3f3f);
      std::vector<long long> dp1(n + 1, 0x3f3f3f3f3f3f3f3f);
      dp1[0] = 0;
      std::deque<int> q{0};

      for (int i = 1; i <= n; i++) {
         while (i - q.front() > m)
            q.pop_front();
         dp[i] = std::min(dp[i], dp[q.front()] + a[i]);

         if (d[i].size() > 1) {
            for (int j = std::max(i - m, 0); j <= i - 1; j++)
               dp[i] = std::min(dp[i], dp1[j] + a[i]);
         } else if (d[i].size() == 1) {
            for (int j = std::max(i - m, 0); j <= i - 1; j++)
               if (d[j].size() == 1 || j == 0) {
                  if (j == 0 || d[j][0] == d[i][0])
                     dp1[i] = std::min(dp1[i], dp1[j] + a[i]);
                  else
                     dp[i] = std::min(dp[i], dp1[j] + a[i]);
               }
         }

         while (!q.empty() && dp[q.back()] >= dp[i])
            q.pop_back();
         q.push_back(i);
      }

      long long ans = LONG_LONG_MAX;
      for (int i = n - m + 1; i <= n; i++)
         ans = std::min(ans, dp[i]);
      std::cout << (ans == 0x3f3f3f3f3f3f3f3f ? -1 : ans) << std::endl;
   }

   return 0;
}
