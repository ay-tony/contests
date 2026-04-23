#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n, V;
   std::cin >> n >> V;

   std::vector<int> w(n + 1), val(n + 1), c(n + 1), dp(V + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> w[i] >> val[i] >> c[i];

   for (int i = 1; i <= n; i++)
      for (int j = V; j >= 0; j--)
         for (int cnt = 1; j - cnt * w[i] >= 0 && cnt <= c[i]; cnt++)
            dp[j] = std::max(dp[j], dp[j - cnt * w[i]] + cnt * val[i]);

   int nmax = 0;
   for (auto d : dp)
      nmax = std::max(nmax, d);
   std::cout << nmax << std::endl;

   return 0;
}
