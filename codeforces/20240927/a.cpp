#include <iostream>
#include <ranges>
#include <vector>

using namespace std;

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  while (t--) {
    int n;
    std::cin >> n;

    std::vector<int> a(n);
    for (int i{}; i < n; i++)
      std::cin >> a[i];

    int nmax{}, nmax_id{-1};
    for (auto [i, v] : std::ranges::views::enumerate(a))
      if (v > nmax)
        nmax = v, nmax_id = i;
      else if (v == nmax && n % 2 == 1 && nmax_id % 2 == 1)
        nmax_id = i;

    std::cout << nmax + n / 2 + ((n % 2 == 1) && (nmax_id % 2 == 0)) << '\n';
  }
}
