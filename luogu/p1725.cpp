#include <climits>
#include <iostream>
#include <queue>
#include <vector>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, l, r;
  std::cin >> n >> l >> r;
  std::vector<int> a(n + 1);
  for (auto &v : a)
    std::cin >> v;

  std::vector<int> dp(n + 1, INT_MIN / 2);
  dp[0] = 0;
  std::deque<std::pair<int, int>> q;
  for (int i{l}; i <= n; i++) {
    if (!q.empty() && i - q.front().second > r)
      q.pop_front();
    while (!q.empty() && q.back().first < dp[i - l])
      q.pop_back();
    q.push_back({dp[i - l], i - l});
    dp[i] = q.front().first + a[i];
  }

  int ans{INT_MIN};
  for (int i{std::max(0, n - r + 1)}; i <= n; i++)
    ans = std::max(ans, dp[i]);
  std::cout << ans << '\n';

  return 0;
}
