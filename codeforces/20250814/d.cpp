#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

const long long P = 998244353;

long long ksm(long long a, long long p) {
   long long ans = 1;
   for (int i = 0; i < 63; i++) {
      if (p & (1ll << i))
         ans = ans * a % P;
      a = a * a % P;
   }
   return ans;
}

long long inv(long long a) {
   return ksm(a, P - 2);
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   int n, m;
   cin >> n >> m;

   vector<tuple<int, int, long long>> a(n);

   for (auto &[l, r, v] : a) {
      long long p, q;
      cin >> l >> r >> p >> q;
      v = p * inv(q);
   }

   ranges::sort(
      a, [](tuple<int, int, long long> lhs, tuple<int, int, long long> rhs) {
         return get<1>(lhs) < get<1>(rhs);
      });

   vector<long long> dp(n + 1);
   dp[0] = 1;

   auto combine = [](long long p1, long long p2) {
      return (p1 + p2 - 2ll * ((p1 * p2) % P) + P * 10) % P;
   };

   for (auto [l, r, v] : a)
      dp[r] = combine(dp[r], (dp[l - 1] * v % P));

   cout << dp[n] << endl;

   return 0;
}
