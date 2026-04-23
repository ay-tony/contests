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
      long long n, mod, ans = 0;
      cin >> n >> mod;
      vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));
      dp[n][0] = 1;

      for (int i = n; i >= 1; i--) {
         for (int j = 0; j <= n - i; j++) {
            dp[i - 1][j] = (dp[i - 1][j] + dp[i][j]) % mod;
            dp[i - 1][j + 1] =
               (dp[i - 1][j + 1] + dp[i][j] * i % mod * (n - i - j + 1) % mod) %
               mod;
         }
      }

      for (int i = 0; i <= n; i++)
         ans = (ans + dp[0][i]) % mod;
      cout << ans << endl;
   }

   return 0;
}
