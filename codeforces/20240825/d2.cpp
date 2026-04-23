#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  while (t--) {
    int n, m;
    std::cin >> n >> m;

    int ans{};
    for (int i{}; i < n; i++) {
      int l;
      std::cin >> l;
      std::vector<int> a(l);
      for (int j{}; j < l; j++)
        std::cin >> a[j];

      std::ranges::sort(a);
      auto ret = std::ranges::unique(a);
      a.erase(ret.begin(), ret.end());

      int pre{a[a.size() - 1] + 1};
      for (int j{}; j < a.size(); j++)
        if (a[j] != j) {
          pre = j;
          break;
        }
      a.push_back(pre);

      std::ranges::sort(a);
      ret = std::ranges::unique(a);
      a.erase(ret.begin(), ret.end());

      int mex{a[a.size() - 1] + 1};
      for (int j{}; j < a.size(); j++)
        if (a[j] != j) {
          mex = j;
          break;
        }
      ans = std::max(ans, mex);
    }

    if (m <= ans)
      std::cout << (1ll * ans * (m + 1)) << '\n';
    else
      std::cout << (1ll * ans * (ans + 1) + 1ll * (ans + 1 + m) * (m - ans) / 2)
                << '\n';
  }

  return 0;
}
