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
    std::string s;
    std::cin >> s;

    std::vector<std::pair<int, char>> b(26);
    for (int i{}; i < 26; i++)
      b[i].second = (char)i + 'a';
    for (auto c : s)
      b[c - 'a'].first++;

    std::ranges::sort(b, std::greater<>());

    while (b[0].first > b[1].first) {
      std::cout << b[0].second;
      b[0].first--;
    }

    while (b[0].first != 0) {
      for (auto &[cnt, ch] : b)
        if (cnt > 0) {
          std::cout << ch;
          cnt--;
        }
    }

    std::cout << '\n';
  }

  return 0;
}
