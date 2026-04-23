#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   int t;
   cin >> t;
   while (t--) {
      long long n, l, r, k;
      cin >> n >> l >> r >> k;

      int tar_bit = 0;
      while ((1ll << tar_bit) <= l)
         tar_bit++;

      if (n == 2) {
         cout << -1 << endl;
      } else if (n % 2 == 0) {
         if ((1ll << tar_bit) > r)
            cout << -1 << endl;
         else if (k <= n - 2)
            cout << l << endl;
         else
            cout << (1ll << tar_bit) << endl;
      } else {
         cout << l << endl;
      }
   }

   return 0;
}
