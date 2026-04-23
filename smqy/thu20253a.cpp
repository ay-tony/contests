#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<int> x(n + 1), y(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> x[i] >> y[i];

   int k1 = 0, k2 = 0, k3 = 0;
   for (int i = 1; i <= n; i++)
      for (int j = i + 1; j <= n; j++)
         if (y[j] - y[i] == x[j] - x[i])
            k1++;
         else if (y[j] - y[i] == 2 * (x[j] - x[i]))
            k2++;
         else if (y[j] - y[i] == 3 * (x[j] - x[i]))
            k3++;

   std::cout << k1 << std::endl << k2 << std::endl << k3 << std::endl;
   return 0;
}
