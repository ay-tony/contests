#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   long long n, m, d;
   std::cin >> n >> m >> d;
   std::vector<long long> a(m + 1), b(m + 1), t(m + 1);
   for (long long i = 1; i <= m; i++) {
      std::cin >> a[i] >> b[i] >> t[i];
   }

   std::vector<std::vector<long long>> dp(2, std::vector<long long>(n + 1));
   std::deque<long long> q;
   for (long long i = 1; i <= m; i++) {
      int cur = i % 2, pre = cur ^ 1;
      long long pitch = (t[i] - t[i - 1]) * d;
      q.clear();

      for (long long j = 1, k = 1; j <= n; j++) {
         while (k <= std::min(n, j + pitch)) {
            while (!q.empty() && dp[pre][q.back()] <= dp[pre][k])
               q.pop_back();
            q.push_back(k);
            k++;
         }
         while (q.front() < j - pitch)
            q.pop_front();
         dp[cur][j] = dp[pre][q.front()] + b[i] - std::abs(a[i] - j);
      }
   }

   std::cout << *std::max_element(dp[m % 2].begin() + 1, dp[m % 2].end()) << std::endl;
   return 0;
}
