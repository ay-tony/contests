#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);

   int n, q;
   std::cin >> n >> q;

   std::vector<bool> is_prime(n + 1, true);
   std::vector<int> prime;
   for (int i = 2; i <= n; i++) {
      if (is_prime[i])
         prime.push_back(i);
      for (auto p : prime) {
         if (1ll * p * i > n)
            break;
         is_prime[p * i] = false;
         if (i % p == 0)
            break;
      }
   }

   while (q--) {
      int k;
      std::cin >> k;
      std::cout << prime[k - 1] << std::endl;
   }
   return 0;
}
