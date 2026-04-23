#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<std::vector<int>> a(n, std::vector<int>(n));
   for (auto &row : a)
      for (auto &col : row)
         std::cin >> col;

   std::vector<int> cur(n);
   for (int i = 0; i < n; i++)
      cur[i] = i;

   auto terminate_state = [&](const std::vector<int> &v) -> bool {
      for (int i = 0; i < v.size(); i++)
         if (v[i] != i)
            return false;
      return true;
   };

   int ans = 0;
   do {
      std::vector bat(cur);
      while (bat.size() != 1) {
         std::vector batp(bat);
         bat.clear();
         for (int i = 0; i * 2 < batp.size(); i++)
            bat.push_back(a[batp[i * 2]][batp[i * 2 + 1]] == 1 ? batp[i * 2] : batp[i * 2 + 1]);
      }
      if (bat[0] == 0)
         ans++;
      std::ranges::next_permutation(cur);
   } while (!terminate_state(cur));

   if (n == 2)
      std::cout << ans / 2 << std::endl;
   else if (n == 4)
      std::cout << ans / 4 << std::endl;
   else
      std::cout << ans / 16 << std::endl;
   return 0;
}
