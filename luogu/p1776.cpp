#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int n, W;
   std::cin >> n >> W;
   std::vector<int> v(n + 1), w(n + 1), m(n + 1), dp(W + 1), dp_pre(W + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> v[i] >> w[i] >> m[i];

   std::deque<int> q;
   for (int i = 1; i <= n; i++) {
      std::copy(dp.begin(), dp.end(), dp_pre.begin());
      for (int k = 0; k < w[i]; k++) {
         q.clear();
         for (int j = k; j <= W; j += w[i]) {
            while (!q.empty() && dp_pre[q.back()] + (j - q.back()) / w[i] * v[i] <= dp[j])
               q.pop_back();
            q.push_back(j);
            if (j - q.front() > w[i] * m[i])
               q.pop_front();
            dp[j] = std::max(dp[j], dp_pre[q.front()] + (j - q.front()) / w[i] * v[i]);
         }
      }
   }

   int ans = 0;
   for (auto d : dp)
      ans = std::max(ans, d);
   std::cout << ans << std::endl;

   return 0;
}
