#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  while (t--) {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto &v : a)
      std::cin >> v;
    std::ranges::sort(a);
    std::cout << a[a.size() / 2] << '\n';
  }

  return 0;
}
