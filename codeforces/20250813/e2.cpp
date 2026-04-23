#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   int t;
   cin >> t;
   while (t--) {
      int n, k;
      cin >> n >> k;
      vector<int> a(n + 1);
      for (int i = 1; i <= n; i++)
         cin >> a[i];

      vector<int> cnt(n + 1);
      vector<int> dp(n + 1);
      auto check_max = [&](int tar) -> bool {
         bool flag = false;
         cnt[0] = 0;
         for (int i = 1; i <= n; i++)
            cnt[i] = cnt[i - 1] + (a[i] >= tar);

         for (int i = 0; i < k; i++)
            dp[i] = 1e9;

         for (int i = k; i <= n; i++) {
            if ((cnt[i] - cnt[i - k]) * 2 >= k)
               dp[i] = 0;
            else
               dp[i] = k - (cnt[i] - cnt[i - k]) * 2;

            if (a[i] >= tar)
               dp[i] = min(dp[i], dp[i - 1] - 1);
            else
               dp[i] = min(dp[i], dp[i - 1] + 1);

            flag |= dp[i] == 0;
         }
         return flag;
      };

      auto check_min = [&](int tar) -> bool {
         bool flag = false;
         cnt[0] = 0;
         for (int i = 1; i <= n; i++)
            cnt[i] = cnt[i - 1] + (a[i] <= tar);

         for (int i = 0; i < k; i++)
            dp[i] = 1e9;

         for (int i = k; i <= n; i++) {
            if ((cnt[i] - cnt[i - k]) * 2 >= k)
               dp[i] = 0;
            else
               dp[i] = k - (cnt[i] - cnt[i - k]) * 2;

            if (a[i] <= tar)
               dp[i] = min(dp[i], dp[i - 1] - 1);
            else
               dp[i] = min(dp[i], dp[i - 1] + 1);

            flag |= dp[i] == 0;
         }
         return flag;
      };

      int l = 1, r = n + 1;
      while (l + 1 < r) {
         int mid = (l + r) >> 1;
         if (check_max(mid))
            l = mid;
         else
            r = mid;
      }
      auto maxans = l;

      l = 0;
      r = n;
      while (l + 1 < r) {
         int mid = (l + r) >> 1;
         if (check_min(mid))
            r = mid;
         else
            l = mid;
      }
      auto minans = r;

      vector<int> dp2(dp), cnt2(cnt);
      cout << (maxans - minans + 1) << '\n';
      for (int i = minans; i <= maxans; i++) {
         check_max(i);
         for (int j = 0; j <= n; j++)
            dp2[j] = dp[j];
         for (int j = 0; j <= n; j++)
            cnt2[j] = cnt[j];

         check_min(i);

         int pl = 1, pr = n;
         for (int j = 1; j <= n; j++)
            if (dp[j] == 0 && dp2[j] == 0) {
               pr = j;
               break;
            }

         for (int j = 1; j <= n; j++)
            if ((cnt[pr] - cnt[j - 1]) * 2 >= (pr - j + 1) &&
                (cnt2[pr] - cnt2[j - 1]) * 2 >= (pr - j + 1)) {
               pl = j;
               break;
            }

         cout << i << ' ' << pl << ' ' << pr << '\n';
      }
   }

   return 0;
}
