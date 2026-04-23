#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<std::vector<int>> h(n + 1, std::vector<int>(n + 1));
   for (int i = 1; i <= n; i++)
      for (int j = 1; j <= n; j++)
         std::cin >> h[i][j];

   for (int i = 1; i <= n; i++) {
      int ans = 0, cur = 0;

      for (int j = 1; j <= n; j++)
         if (h[i][j] > cur) {
            ans++;
            cur = h[i][j];
         }
      std::cout << ans << ' ';

      ans = cur = 0;
      for (int j = n; j >= 1; j--)
         if (h[i][j] > cur) {
            ans++;
            cur = h[i][j];
         }
      std::cout << ans << ' ';

      ans = cur = 0;
      for (int j = 1; j <= n; j++)
         if (h[j][i] > cur) {
            ans++;
            cur = h[j][i];
         }
      std::cout << ans << ' ';

      ans = cur = 0;
      for (int j = n; j >= 1; j--)
         if (h[j][i] > cur) {
            ans++;
            cur = h[j][i];
         }
      std::cout << ans << '\n';
   }
   return 0;
}
