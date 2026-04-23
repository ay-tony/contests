#include <iostream>
#include <vector>

int main() {
   int n, s, x;
   std::cin >> n >> s >> x;
   std::vector<int> v(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> v[i];

   int dis = 0;
   for (int i = 1; i <= n; i++) {
      if (v[i] == 0)
         dis += x;
      else if (v[i] >= 1)
         dis += x - v[i];

      if (dis >= s) {
         std::cout << i << std::endl;
         break;
      } else if (i == n) {
         std::cout << -1 << std::endl;
         break;
      }
   }
   return 0;
}
