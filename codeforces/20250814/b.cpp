#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   int t;
   cin >> t;
   while (t--) {
      long long a, b, k;
      cin >> a >> b >> k;

      if (a <= k && b <= k)
         cout << 1 << endl;
      else if (a == 0 || b == 0)
         cout << 1 << endl;
      else if (a / gcd(a, b) <= k && b / gcd(a, b) <= k)
         cout << 1 << endl;
      else
         cout << 2 << endl;
   }

   return 0;
}
