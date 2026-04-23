#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);

   int t;
   std::cin >> t;
   while (t--) {
      int q, m;
      std::cin >> q >> m;

      struct node {
         int l, r;
         long long mul;
      };

      std::vector<node> tr(1 + q * 4);

      auto ls = [](int p) { return p << 1; };

      auto rs = [](int p) { return p << 1 | 1; };

      auto update = [&](int p) { tr[p].mul = tr[ls(p)].mul * tr[rs(p)].mul % m; };

      auto build = [&](this auto &&self, int l, int r, int p) -> void {
         tr[p] = {.l = l, .r = r, .mul = 1};
         if (l == r)
            return;
         int mid = (l + r) >> 1;
         self(l, mid, ls(p));
         self(mid + 1, r, rs(p));
      };

      auto modify = [&](this auto &&self, int p, int tar, int v) -> void {
         if (tr[p].l == tr[p].r) {
            tr[p].mul = v;
            return;
         }

         int mid = (tr[p].l + tr[p].r) >> 1;
         if (tar <= mid)
            self(ls(p), tar, v);
         else
            self(rs(p), tar, v);
         update(p);
      };

      build(1, q, 1);

      for (int i = 1; i <= q; i++) {
         int opt, x;
         std::cin >> opt >> x;
         if (opt == 1)
            modify(1, i, x);
         else
            modify(1, x, 1);
         std::cout << tr[1].mul << std::endl;
      }
   }

   return 0;
}
