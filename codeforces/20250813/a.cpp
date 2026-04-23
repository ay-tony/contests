#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) {
    int n, c;
    cin >> n >> c;
    vector<int> v(n);
    for (auto &vv : v)
      std::cin >> vv;

    for (auto &vv : v) {
      int cnt = 0;
      while (vv <= c) {
        vv *= 2;
        cnt++;
      }
      vv = cnt;
    }

    std::ranges::sort(v);

    int cur = 1, ans = 0;
    for (auto vv : v)
      if (vv >= cur) {
        cur++;
        ans++;
      }

    cout << n - ans << '\n';
  }

  return 0;
}
