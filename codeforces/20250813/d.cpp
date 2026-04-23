#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> p(n);
    for (auto &v : p)
      cin >> v;

    vector<int> len(n);
    len[0] = 1;
    len[1] = 1 + (p[0] > p[1]);
    for (int i = 2; i < n; i++)
      len[i] = p[i - 1] > p[i] ? len[i - 1] + 1 : len[i - 2] + 1;

    vector<long long> dp(n);
    dp[0] = 1;
    dp[1] = 1 + len[1];
    for (int i = 2; i < n; i++)
      dp[i] = p[i - 1] > p[i] ? dp[i - 1] + i + 1 : dp[i - 2] + i - 1 + 1 + 1;

    long long ans{};
    for (auto v : dp)
      ans += v;

    cout << ans << '\n';
  }

  return 0;
}
