#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);

   long long n, m, r, P;
   std::cin >> n >> m >> r >> P;
   std::vector<long long> a(n + 1);
   for (long long i = 1; i <= n; i++)
      std::cin >> a[i];

   std::vector<std::vector<long long>> e(n + 1);
   for (long long i = 1; i < n; i++) {
      long long u, v;
      std::cin >> u >> v;
      e[u].push_back(v);
      e[v].push_back(u);
   }

   std::vector<long long> fa(n + 1), size(n + 1), mson(n + 1), dep(n + 1);
   auto dfs1 = [&](this auto &&dfs1, long long cur, long long _fa) -> void {
      fa[cur] = _fa;
      dep[cur] = dep[_fa] + 1;
      size[cur] = 1;
      mson[cur] = 0;
      long long msonsize = 0;
      for (auto son : e[cur])
         if (son != _fa) {
            dfs1(son, cur);
            size[cur] += size[son];
            if (size[son] > msonsize) {
               msonsize = size[son];
               mson[cur] = son;
            }
         }
   };
   dfs1(r, 0);

   std::vector<long long> dfn(n + 1), top(n + 1);
   auto dfs2 = [&](this auto &&dfs2, long long cur, long long _dfn, long long _top) -> void {
      dfn[cur] = _dfn++;
      top[cur] = _top;

      for (auto son : e[cur])
         if (son == mson[cur]) {
            dfs2(son, _dfn, _top);
            _dfn += size[son];
            break;
         }

      for (auto son : e[cur])
         if (son != mson[cur] && son != fa[cur]) {
            dfs2(son, _dfn, son);
            _dfn += size[son];
         }
   };
   dfs2(r, 1, r);

   struct node {
      long long l, r;
      long long sum;
      long long lazy;
   };

   std::vector<node> tr(n * 4 + 1);

   auto ls = [&](long long p) { return p << 1; };

   auto rs = [&](long long p) { return p << 1 | 1; };

   auto pushdown = [&](long long p) {
      if (tr[p].lazy) {
         tr[ls(p)].lazy += tr[p].lazy;
         tr[rs(p)].lazy += tr[p].lazy;
         tr[ls(p)].sum += (tr[ls(p)].r - tr[ls(p)].l + 1) * tr[p].lazy;
         tr[rs(p)].sum += (tr[rs(p)].r - tr[rs(p)].l + 1) * tr[p].lazy;
         tr[p].lazy = 0;
      }
   };

   auto update = [&](long long p) { tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum; };

   auto build = [&](this auto &&build, long long l, long long r, long long p) {
      tr[p].l = l;
      tr[p].r = r;
      tr[p].lazy = 0;

      if (l == r) {
         tr[p].sum = 0;
         return;
      }

      long long mid = (l + r) >> 1;
      build(l, mid, ls(p));
      build(mid + 1, r, rs(p));
      update(p);
   };
   build(1, n, 1);

   auto add = [&](this auto &&add, long long l, long long r, long long val, long long p) {
      if (l <= tr[p].l && tr[p].r <= r) {
         tr[p].sum += val * (tr[p].r - tr[p].l + 1);
         tr[p].lazy += val;
         return;
      }

      long long mid = (tr[p].l + tr[p].r) >> 1;
      pushdown(p);
      if (l <= mid)
         add(l, r, val, ls(p));
      if (r >= mid + 1)
         add(l, r, val, rs(p));
      update(p);
   };

   auto query = [&](this auto &&query, long long l, long long r, long long p) -> long long {
      if (l <= tr[p].l && tr[p].r <= r)
         return tr[p].sum;

      long long ans = 0;
      long long mid = (tr[p].l + tr[p].r) >> 1;
      pushdown(p);
      if (l <= mid)
         ans += query(l, r, ls(p));
      if (mid + 1 <= r)
         ans += query(l, r, rs(p));
      update(p);

      return ans;
   };

   for (long long i = 1; i <= n; i++)
      add(dfn[i], dfn[i], a[i], 1);

   while (m--) {
      long long opt, x, y, z;
      std::cin >> opt;
      if (opt == 1) {
         std::cin >> x >> y >> z;
         while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]])
               std::swap(x, y);
            add(dfn[top[x]], dfn[x], z, 1);
            x = fa[top[x]];
         }
         if (dfn[x] > dfn[y])
            std::swap(x, y);
         add(dfn[x], dfn[y], z, 1);
      } else if (opt == 2) {
         std::cin >> x >> y;
         long long ans = 0;
         while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]])
               std::swap(x, y);
            ans += query(dfn[top[x]], dfn[x], 1);
            x = fa[top[x]];
         }
         if (dfn[x] > dfn[y])
            std::swap(x, y);
         ans += query(dfn[x], dfn[y], 1);
         std::cout << ans % P << std::endl;
      } else if (opt == 3) {
         std::cin >> x >> z;
         add(dfn[x], dfn[x] + size[x] - 1, z, 1);
      } else {
         std::cin >> x;
         std::cout << query(dfn[x], dfn[x] + size[x] - 1, 1) % P << std::endl;
      }
   }
   return 0;
}
