#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int n, m;
   std::cin >> n >> m;
   std::vector<int> a(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> a[i];

   std::vector<int> dp(n + 1);
   std::deque<int> q = {0};
   for (int i = 1; i <= n; i++) {
      if (i - q.front() > m)
         q.pop_front();
      dp[i] = dp[q.front()] + a[i];
      while (!q.empty() && dp[q.back()] >= dp[i])
         q.pop_back();
      q.push_back(i);
   }

   int ans = 0xffffff;
   for (int i = std::max(n - m + 1, 1); i <= n; i++)
      ans = std::min(ans, dp[i]);
   std::cout << ans << std::endl;

   return 0;
}
