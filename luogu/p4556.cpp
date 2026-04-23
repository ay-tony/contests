#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);

   int n, m;
   std::cin >> n >> m;

   std::vector<std::vector<int>> e(n + 1);
   for (int i = 1; i < n; i++) {
      int a, b;
      std::cin >> a >> b;
      e[a].push_back(b);
      e[b].push_back(a);
   }

   std::vector<std::vector<int>> fa(n + 1, std::vector<int>(25));
   std::vector<int> dep(n + 1);
   auto build_lca = [&](this auto &&build_lca, int cur, int f) -> void {
      fa[cur][0] = f;
      for (int i = 1; i < 25; i++)
         fa[cur][i] = fa[fa[cur][i - 1]][i - 1];
      dep[cur] = dep[f] + 1;
      for (auto son : e[cur])
         if (son != f)
            build_lca(son, cur);
   };

   auto get_lca = [&](int u, int v) -> int {
      if (dep[u] < dep[v])
         std::swap(u, v);
      for (int i = 24; i >= 0; i--)
         if (dep[fa[u][i]] >= dep[v])
            u = fa[u][i];
      for (int i = 24; i >= 0; i--)
         if (fa[u][i] != fa[v][i]) {
            u = fa[u][i];
            v = fa[v][i];
         }
      return u == v ? u : fa[u][0];
   };

   build_lca(1, 0);

   struct node {
      int l, r;
      int ls, rs;
      int nmax;
   };

   std::vector<node> tr{{.l = 0, .r = 0, .ls = 0, .rs = 0, .nmax = 0}};

   auto newnode = [&](int l, int r) -> int {
      tr.push_back({l, r, 0, 0, 0});
      return (int)tr.size() - 1;
   };

   std::vector<int> root(n + 1);
   for (int i = 1; i <= n; i++)
      root[i] = newnode(0, 100000);

   auto add = [&](this auto &&add, int k, int v, int p) -> void {
      if (tr[p].l == tr[p].r) {
         tr[p].nmax += v;
         return;
      }

      int mid = (tr[p].l + tr[p].r) >> 1;
      if (k <= mid)
         add(k, v, tr[p].ls ? tr[p].ls : tr[p].ls = newnode(tr[p].l, mid));
      else
         add(k, v, tr[p].rs ? tr[p].rs : tr[p].rs = newnode(mid + 1, tr[p].r));

      tr[p].nmax = std::max(tr[tr[p].ls].nmax, tr[tr[p].rs].nmax);
   };

   auto merge = [&](this auto &merge, int pl, int pr) -> int {
      if (pl == 0 || pr == 0)
         return pl + pr;

      if (tr[pl].l == tr[pl].r) {
         tr[pl].nmax += tr[pr].nmax;
         return pl;
      }

      tr[pl].ls = merge(tr[pl].ls, tr[pr].ls);
      tr[pl].rs = merge(tr[pl].rs, tr[pr].rs);
      tr[pl].nmax = std::max(tr[tr[pl].ls].nmax, tr[tr[pl].rs].nmax);

      return pl;
   };

   auto query = [&](this auto &query, int p) -> int {
      if (tr[p].l == tr[p].r)
         return tr[p].l;
      return tr[tr[p].ls].nmax >= tr[tr[p].rs].nmax ? query(tr[p].ls) : query(tr[p].rs);
   };

   while (m--) {
      int x, y, z;
      std::cin >> x >> y >> z;
      add(z, 1, root[x]);
      add(z, 1, root[y]);

      int p = get_lca(x, y);
      add(z, -1, root[p]);
      if (fa[p][0] != 0)
         add(z, -1, root[fa[p][0]]);
   }

   std::vector<int> ans(n + 1);

   auto dfs_ans = [&](this auto &&dfs_ans, int cur) -> void {
      for (auto son : e[cur])
         if (son != fa[cur][0]) {
            dfs_ans(son);
            root[cur] = merge(root[cur], root[son]);
         }
      ans[cur] = query(root[cur]);
   };

   dfs_ans(1);

   for (int i = 1; i <= n; i++)
      std::cout << ans[i] << std::endl;

   return 0;
}
