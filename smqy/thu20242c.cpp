#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int t;
   std::cin >> t;
   while (t--) {
      int n, k;
      std::cin >> n >> k;
      std::vector<std::pair<int, int>> v(k + 1);
      for (int i = 1; i <= k; i++)
         std::cin >> v[i].first >> v[i].second;

      bool flag = false;
      for (auto [p, x] : v) {
         if (x > p)
            flag = true;
      }
      if (flag) {
         std::cout << -1 << std::endl;
         continue;
      }

      for (auto &[p, x] : v)
         x = p - x;
      std::ranges::sort(v);

      struct node {
         int l, r;
         int sum;
      };

      std::vector<node> tr(n * 4 + 1);

      auto build = [&](this auto &&build, int l, int r, int p) {
         tr[p] = {.l = l, .r = r, .sum = r - l + 1};
         if (l == r)
            return;
         int mid = (l + r) >> 1;
         build(l, mid, p << 1);
         build(mid + 1, r, p << 1 | 1);
      };

      build(1, n, 1);

      auto add = [&](this auto &&add, int k, int p) {
         tr[p].sum--;
         if (tr[p].l == tr[p].r)
            return;
         int mid = (tr[p].l + tr[p].r) >> 1;
         if (k <= mid)
            add(k, p << 1);
         else
            add(k, p << 1 | 1);
      };

      auto kth = [&](this auto &&kth, int k, int p) -> int {
         if (tr[p].l == tr[p].r)
            return tr[p].l;
         if (k <= tr[p << 1].sum)
            return kth(k, p << 1);
         else
            return kth(k - tr[p << 1].sum, p << 1 | 1);
      };

      std::vector<int> ans(n + 1);
      for (int i = k; i >= 1; i--) {
         auto [p, x] = v[i];
         ans[p] = kth(p - x, 1);
         add(ans[p], 1);
         for (int j = p - 1; j > v[i - 1].first; j--) {
            ans[j] = kth(1, 1);
            add(ans[j], 1);
         }
      }
      for (int i = v[k].first + 1; i <= n; i++)
         ans[i] = i;

      for (int i = 1; i <= n; i++)
         std::cout << ans[i] << ' ';
      std::cout << std::endl;
   }
   return 0;
}
