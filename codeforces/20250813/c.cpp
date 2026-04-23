#include <algorithm>
#include <climits>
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
    vector<int> a(n);
    for (auto &v : a)
      cin >> v;

    int nmin = 1e9;
    bool flag = true;
    for (auto v : a) {
      if (nmin * 2 <= v)
        flag = false;
      nmin = min(nmin, v);
    }

    cout << (flag ? "YES" : "NO") << endl;
  }

  return 0;
}
