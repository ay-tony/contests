#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<int> p(2 * n + 1), d(2 * n + 1);
   std::vector<bool> able(n + 1);
   for (int i = 1; i <= n; i++) {
      std::cin >> p[i] >> d[i];
      p[i + n] = p[i];
      d[i + n] = d[i];
   }

   auto solve = [&](bool rev) {
      std::vector<long long> dp(2 * n + 1), sum(2 * n + 1);
      for (int i = 1; i <= n * 2; i++)
         dp[i] = p[i] - d[i];
      for (int i = 1; i <= n * 2; i++)
         sum[i] = sum[i - 1] + dp[i];

      std::deque<int> q;
      for (int i = 1; i < n * 2; i++) {
         while (!q.empty() && sum[q.back()] >= sum[i])
            q.pop_back();
         q.push_back(i);
         if (i - q.front() >= n)
            q.pop_front();
         if (i >= n && sum[q.front()] - sum[i - n] >= 0) {
            if (rev)
               able[n - (i - n + 1) + 1] = true;
            else
               able[i - n + 1] = true;
         }
      }
   };

   solve(false);

   std::vector oldp(p), oldd(d);
   for (int i = 1; i <= n; i++)
      p[i] = oldp[n - i + 1];
   for (int i = 1; i <= n; i++)
      p[i + n] = p[i];
   for (int i = 1; i < n; i++)
      d[i] = oldd[n - i];
   for (int i = 1; i <= n; i++)
      d[i + n] = d[i];

   solve(true);

   for (int i = 1; i <= n; i++)
      std::cout << (able[i] ? "TAK" : "NIE") << std::endl;

   return 0;
}
