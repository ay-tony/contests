#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int n, s;
   std::cin >> n >> s;
   std::vector<int> t(n + 1), f(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> t[i] >> f[i];
   std::vector<int> T(n + 1), F(n + 1);
   for (int i = 1; i <= n; i++) {
      T[i] = T[i - 1] + t[i];
      F[i] = F[i - 1] + f[i];
   }

   std::vector<int> dp(n + 1);
   std::deque<int> q = {0};

   auto slope = [&](int a, int b) -> double { return 1.0 * (dp[b] - dp[a]) / (F[b] - F[a]); };

   for (int i = 1; i <= n; i++) {
      while (q.size() >= 2) {
         auto f1 = q.front();
         q.pop_front();
         auto f2 = q.front();
         if (slope(f1, f2) > T[i]) {
            q.push_front(f1);
            break;
         }
      }
      dp[i] = dp[q.front()] + T[i] * (F[i] - F[q.front()]);
      while (q.size() >= 2) {
         auto b1 = q.back();
         q.pop_back();
         auto b2 = q.back();
         if (slope(b2, b1) < slope(b1, i)) {
            q.push_back(b1);
            q.push_back(i);
            break;
         }
      }
   }

   for (int i = 1; i <= n; i++)
      std::cout << dp[i] << std::endl;

   // std::cout << dp[n] << std::endl;
   return 0;
}
