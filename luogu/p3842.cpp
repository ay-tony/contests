#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;
   std::vector<int> l(n), r(n);
   for (int i = 0; i < n; i++)
      std::cin >> l[i] >> r[i];

   int dp0 = r[0] - 1, dp1 = r[0] - 1 + r[0] - l[0];
   for (int i = 1; i < n; i++) {
      int ndp0, ndp1;

      ndp0 = std::min(r[i] - l[i] + dp0 + std::abs(r[i - 1] - l[i]),
                      r[i] - l[i] + dp1 + std::abs(l[i - 1] - l[i]));
      ndp1 = std::min(r[i] - l[i] + dp0 + std::abs(r[i - 1] - r[i]),
                      r[i] - l[i] + dp1 + std::abs(l[i - 1] - r[i]));

      dp0 = ndp0;
      dp1 = ndp1;
   }

   dp0 += n - r[n - 1];
   dp1 += n - l[n - 1];

   std::cout << (std::min(dp0, dp1) + n - 1) << std::endl;

   return 0;
}
