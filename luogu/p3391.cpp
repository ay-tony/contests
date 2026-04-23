#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);

   int n, m;
   std::cin >> n >> m;

   struct node {
      int k, v;
      int l, r;
      int size;
      bool rev;
   };
   std::vector<node> tr{{.k = rand(), .v = 0, .l = 0, .r = 0, .size = 0, .rev = false}};

   auto pushdown = [&](int p) {
      if (tr[p].rev) {
         if (tr[p].l) {
            tr[tr[p].l].rev ^= tr[p].rev;
            std::swap(tr[tr[p].l].l, tr[tr[p].l].r);
         }
         if (tr[p].r) {
            tr[tr[p].r].rev ^= tr[p].rev;
            std::swap(tr[tr[p].r].l, tr[tr[p].r].r);
         }
         tr[p].rev = false;
      }
   };

   auto update = [&](int p) { tr[p].size = tr[tr[p].l].size + tr[tr[p].r].size + 1; };

   auto newnode = [&](int v) -> int {
      tr.push_back({.k = rand(), .v = v, .l = 0, .r = 0, .size = 1, .rev = false});
      return (int)tr.size() - 1;
   };

   auto split = [&](this auto &&self, int p, int k) -> std::pair<int, int> {
      if (p == 0)
         return {0, 0};
      pushdown(p);
      if (k <= tr[tr[p].l].size) {
         auto [pl, pr] = self(tr[p].l, k);
         tr[p].l = pr;
         update(p);
         return {pl, p};
      } else {
         auto [pl, pr] = self(tr[p].r, k - tr[tr[p].l].size - 1);
         tr[p].r = pl;
         update(p);
         return {p, pr};
      }
   };

   auto merge = [&](this auto &&self, int pl, int pr) -> int {
      if (pl == 0 || pr == 0)
         return pl + pr;
      if (tr[pl].k <= tr[pr].k) {
         pushdown(pl);
         tr[pl].r = self(tr[pl].r, pr);
         update(pl);
         return pl;
      } else {
         pushdown(pr);
         tr[pr].l = self(pl, tr[pr].l);
         update(pr);
         return pr;
      }
   };

   int root = newnode(1);
   for (int i = 2; i <= n; i++)
      root = merge(root, newnode(i));

   while (m--) {
      int l, r;
      std::cin >> l >> r;
      auto [pl, pt] = split(root, l - 1);
      auto [p, pr] = split(pt, r - l + 1);
      tr[p].rev ^= true;
      std::swap(tr[p].l, tr[p].r);
      root = merge(merge(pl, p), pr);
   }

   auto dfs = [&](this auto &&self, int p) -> void {
      if (p == 0)
         return;
      pushdown(p);
      self(tr[p].l);
      std::cout << tr[p].v << ' ';
      self(tr[p].r);
   };

   dfs(root);
   std::cout << std::endl;

   return 0;
}
