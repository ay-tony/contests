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
    std::vector<std::pair<int, int>> a{{0, 0}};
    for (int i = 0; i < m; i++) {
      int l, r;
      std::cin >> l >> r;
      a.push_back({l, r});
    }

    int64_t ans{};

    std::ranges::sort(a);
    for (int i{1}; i < m + 1; i++) {
      auto [l, r] = a[i];
      auto [pl, pr] = a[i - 1];
      for (int j = pr + 1; j < l; j++) {
        std::cout << j << ' ' << j - 1 << '\n';
        ans += j - 1;
      }
      auto len = r - l + 1;
      ans += 1ll * len * (l - 1);
      ans += 1ll * (len - 1) * (len - 2) / 2;
      std::cout << l << ' ' << r << ' ' << 1ll * (len - 1) * (len - 2) / 2
                << ' ' << 1ll * len * (l - 1) << '\n';
    }

    auto [l, r] = a[a.size() - 1];
    for (int j = r + 1; j <= n; j++)
      ans += j - 1;

    std::cout << ans << '\n';
  }

  return 0;
}
