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
   };

   std::vector<node> nodes{{.k = 0, .v = 0, .l = 0, .r = 0, .size = 0}};
   int root = -1;

   auto update = [&](int cur) -> void { nodes[cur].size = nodes[nodes[cur].l].size + nodes[nodes[cur].r].size + 1; };

   auto newnode = [&](int v) -> int {
      nodes.push_back({.k = rand(), .v = v, .l = 0, .r = 0, .size = 1});
      return (int)nodes.size() - 1;
   };

   auto split = [&](this auto &&self, int v, int cur) -> std::pair<int, int> {
      if (cur == 0)
         return {0, 0};
      if (nodes[cur].v <= v) {
         auto [pl, pr] = self(v, nodes[cur].r);
         nodes[cur].r = pl;
         update(cur);
         return {cur, pr};
      } else {
         auto [pl, pr] = self(v, nodes[cur].l);
         nodes[cur].l = pr;
         update(cur);
         return {pl, cur};
      }
   };

   auto merge = [&](this auto &&self, int pl, int pr) -> int {
      if (pl == 0 || pr == 0)
         return pl + pr;
      if (nodes[pl].k <= nodes[pr].k) {
         nodes[pl].r = self(nodes[pl].r, pr);
         update(pl);
         return pl;
      } else {
         nodes[pr].l = self(pl, nodes[pr].l);
         update(pr);
         return pr;
      }
   };

   auto kth = [&](this auto &&self, int cur, int k) -> int {
      if (k <= nodes[nodes[cur].l].size)
         return self(nodes[cur].l, k);
      else if (k == nodes[nodes[cur].l].size + 1)
         return cur;
      else
         return self(nodes[cur].r, k - 1 - nodes[nodes[cur].l].size);
   };

   for (int i = 1; i <= n; i++) {
      int x;
      std::cin >> x;
      int cur = newnode(x);
      if (root == -1)
         root = cur;
      else {
         auto [pl, pr] = split(x, root);
         root = merge(merge(pl, cur), pr);
      }
   }

   int last = 0, ret = 0;
   while (m--) {
      int opt, x;
      std::cin >> opt >> x;
      x ^= last;
      if (opt == 1) {
         int cur = newnode(x);
         if (root == -1)
            root = cur;
         else {
            auto [pl, pr] = split(x, root);
            root = merge(merge(pl, cur), pr);
         }
      } else if (opt == 2) {
         auto [pl, pt] = split(x - 1, root);
         auto [px, pr] = split(x, pt);
         auto npx = merge(nodes[px].l, nodes[px].r);
         root = merge(merge(pl, npx), pr);
      } else if (opt == 3) {
         int ans = 1;
         if (root != -1) {
            auto [pl, pr] = split(x - 1, root);
            ans = nodes[pl].size + 1;
            root = merge(pl, pr);
         }
         last = ans;
         ret ^= last;
      } else if (opt == 4) {
         int cur = kth(root, x);
         last = nodes[cur].v;
         ret ^= last;
      } else if (opt == 5) {
         auto [pl, pr] = split(x - 1, root);
         int cur = kth(pl, nodes[pl].size);
         root = merge(pl, pr);
         last = nodes[cur].v;
         ret ^= last;
      } else {
         auto [pl, pr] = split(x, root);
         int cur = kth(pr, 1);
         root = merge(pl, pr);
         last = nodes[cur].v;
         ret ^= last;
      }
   }
   std::cout << ret << std::endl;
   return 0;
}
