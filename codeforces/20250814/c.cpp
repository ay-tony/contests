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
      long long l, r;
      cin >> l >> r;

      auto cal = [&](long long num) -> long long {
         return r / num - (l - 1) / num;
      };

      long long ans = r - l + 1;

      ans -= cal(2);
      ans -= cal(3);
      ans -= cal(5);
      ans -= cal(7);

      ans += cal(6);
      ans += cal(10);
      ans += cal(14);
      ans += cal(15);
      ans += cal(21);
      ans += cal(35);

      ans -= cal(3 * 5 * 7);
      ans -= cal(2 * 5 * 7);
      ans -= cal(2 * 3 * 7);
      ans -= cal(2 * 3 * 5);

      ans += cal(2 * 3 * 5 * 7);

      cout << ans << endl;
   }

   return 0;
}
