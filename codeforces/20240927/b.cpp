#include <iostream>
#include <map>
#include <print>
#include <ranges>
#include <vector>

using namespace std;

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  while (t--) {
    int n, q;
    std::cin >> n >> q;

    std::vector<int> a(n);
    for (auto &v : a)
      std::cin >> v;

    std::vector<long long> qs(q);
    for (auto &v : qs)
      std::cin >> v;

    std::map<long long, int> mp;
    for (auto i : std::views::iota(0, static_cast<int>(a.size()))) {
      if (i != 0) {
        long long result{1ll * i * (n - i)};
        if (!mp.contains(result))
          mp[result] = 0;
        mp[result] += a[i] - a[i - 1] - 1;
      }

      long long result{1ll * (i) * (n - i - 1) + n - 1};
      if (!mp.contains(result))
        mp[result] = 0;
      mp[result] += 1;
    }

    for (auto v : qs)
      if (mp.contains(v))
        std::print("{} ", mp[v]);
      else
        std::print("0 ");
    std::print("\n");
  }
  return 0;
}
