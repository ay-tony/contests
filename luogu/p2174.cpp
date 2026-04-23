#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n, V;
   std::cin >> n >> V;

   std::vector<int> w(n + 1), val(n + 1), dp(V + 1);

   for (int i = 1; i <= n; i++)
      std::cin >> w[i] >> val[i];

   for (int j = 0; j <= V; j++)
      for (int i = 1; i <= n; i++)
         if (j - w[i] >= 0)
            dp[j] = std::max(dp[j - w[i]] + val[i], dp[j]);

   int nmax = 0;
   for (auto v : dp)
      nmax = std::max(v, nmax);

   std::cout << nmax << std::endl;
   return 0;
}
