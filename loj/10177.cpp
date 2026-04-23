#include <algorithm>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>

int main() {
   long long n, k;
   std::cin >> n >> k;
   std::vector<long long> e(n + 1);
   for (long long i = 1; i <= n; i++)
      std::cin >> e[i];

   std::vector<long long> dp(n + 1);
   std::deque<long long> q = {0};
   for (long long i = 1; i <= n; i++) {
      if (i - q.front() > k + 1)
         q.pop_front();
      dp[i] = dp[q.front()] + e[i];
      while (!q.empty() && dp[q.back()] >= dp[i])
         q.pop_back();
      q.push_back(i);
   }

   long long sum = std::accumulate(e.begin(), e.end(), 0ll);
   long long ans = 0xfffffffffffffff;
   for (long long i = std::max(1ll, n - k); i <= n; i++)
      ans = std::min(ans, dp[i]);
   std::cout << sum - ans << std::endl;

   return 0;
}
