#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   long long n, l;
   std::cin >> n >> l;
   std::vector<long long> c(n + 1), s(n + 1);
   for (long long i = 1; i <= n; i++) {
      std::cin >> c[i];
      s[i] = s[i - 1] + c[i];
   }
   std::vector<long long> dp(n + 1);
   std::deque<long long> q = {0};

   auto slope = [&](long long a, long long b) -> double {
      long long ax = s[a] + a;
      long long bx = s[b] + b;
      long long ay = dp[a] + (s[a] + a) * (s[a] + a);
      long long by = dp[b] + (s[b] + b) * (s[b] + b);
      return 1.0 * (double)(by - ay) / (double)(bx - ax);
   };

   auto pow = [](long long a) -> long long { return a * a; };

   for (long long i = 1; i <= n; i++) {
      long long k = 2 * (i - 1 + s[i] - l);
      while (q.size() >= 2) {
         long long f1 = q.front();
         q.pop_front();
         long long f2 = q.front();
         if (slope(f1, f2) >= (double)k) {
            q.push_front(f1);
            break;
         }
      }

      dp[i] = dp[q.front()] + pow(i - q.front() - 1 + s[i] - s[q.front()] - l);

      while (q.size() >= 2) {
         long long b1 = q.back();
         q.pop_back();
         long long b2 = q.back();
         if (slope(b2, b1) < slope(b1, i)) {
            q.push_back(b1);
            break;
         }
      }
      q.push_back(i);
   }

   std::cout << dp[n] << std::endl;
   return 0;
}
