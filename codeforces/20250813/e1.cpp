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
    auto check = [&](int tar) -> bool {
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

        if (dp[i] == 0)
          return true;
      }
      return false;
    };

    int l = 1, r = n + 1;
    while (l + 1 < r) {
      int mid = (l + r) >> 1;
      if (check(mid))
        l = mid;
      else
        r = mid;
    }

    check(l);

    int pl = 1, pr = n;
    for (int i = 1; i <= n; i++)
      if (dp[i] == 0) {
        pr = i;
        break;
      }

    for (int i = 1; i <= n; i++)
      if ((cnt[pr] - cnt[i - 1]) * 2 >= (pr - i + 1)) {
        pl = i;
        break;
      }

    cout << l << ' ' << pl << ' ' << pr << '\n';
  }

  return 0;
}
