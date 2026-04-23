#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <type_traits>
#include <vector>

template <std::integral T = int> T read() {
   int ch = getchar();
   T ret = 0;
   while (ch < '0' || ch > '9')
      ch = getchar();
   while (ch >= '0' && ch <= '9') {
      ret = ret * 10 + ch - '0';
      ch = getchar();
   }
   return ret;
}

template <std::integral... Args> void read(Args &...args) {
   ((args = read<std::remove_reference_t<decltype(args)>>()), ...);
}

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n, m, k;
   read(n, m, k);

   std::vector<int> x(n + 1), y(n + 1);
   for (int i = 0; i < n; i++)
      read(x[i], y[i]);

   std::vector<int> l(n + 1, 1), h(n + 1, m), sum(n + 1);
   for (int i = 1; i <= k; i++) {
      int p = read();
      read(l[p], h[p]);
      l[p]++;
      h[p]--;
      sum[p]++;
   }

   for (int i = 1; i <= n; i++)
      sum[i] += sum[i - 1];

   std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 1e9));

   for (int i = l[0]; i <= h[0]; i++)
      dp[0][i] = 0;

   for (int i = 0; i <= n - 1; i++) {
      for (int j = l[i]; j + x[i] <= h[i + 1]; j++)
         dp[i + 1][j + x[i]] =
            std::min({dp[i + 1][j + x[i]], dp[i][j] + 1, dp[i + 1][j] + 1});

      for (int j = l[i]; j <= h[i]; j++) {
         if (j - y[i] >= l[i + 1] && j - y[i] <= h[i + 1])
            dp[i + 1][j - y[i]] = std::min(dp[i + 1][j - y[i]], dp[i][j]);
         if (h[i + 1] == m) {
            if (j != m)
               dp[i + 1][m] =
                  std::min(dp[i + 1][m], dp[i][j] + (m - j + x[i] - 1) / x[i]);
            else
               dp[i + 1][m] = std::min(dp[i + 1][m], dp[i][j] + 1);
         }
      }
   }

   int nmin = 1e9;
   for (int j = l[n]; j <= h[n]; j++)
      nmin = std::min(nmin, dp[n][j]);

   if (nmin < 1e9) {
      std::cout << 1 << std::endl;
      std::cout << nmin << std::endl;
   } else {
      std::cout << 0 << std::endl;
      for (int i = 1; i <= n; i++) {
         bool flag = false;
         for (int j = l[i]; j <= h[i]; j++)
            if (dp[i][j] < nmin) {
               flag = true;
               break;
            }
         if (!flag) {
            std::cout << sum[i - 1] << std::endl;
            break;
         }
      }
   }

   return 0;
}
