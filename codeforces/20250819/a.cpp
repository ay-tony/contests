#include <algorithm>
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
      long long a, b, x, y;
      cin >> a >> b >> x >> y;
      long long ans = 0;

      if (a == b + 1 && (a ^ 1) == b)
         ans = y;
      else if (a <= b) {
         while (a < b) {
            if ((a & 1) == 0)
               ans += min(x, y);
            else
               ans += x;
            a++;
         }

      } else
         ans = -1;

      cout << ans << endl;
   }

   return 0;
}
