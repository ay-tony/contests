#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);
   long long n, q;
   std::cin >> n >> q;

   std::vector<long long> a(n + 1);
   for (long long i = 1; i <= n; i++)
      std::cin >> a[i];

   struct node {
      long long l, r;
      long long left[3];
      long long sum;
      long long need0, need1, need2, need01, need12, need02, noneed;
      long long lazy;
   };

   std::vector<node> tr(n * 4 + 1);

   auto ls = [](long long x) { return x << 1; };

   auto rs = [](long long x) { return x << 1 | 1; };

   auto update = [&](long long p) {
      for (long long i = 0; i < 3; i++)
         tr[p].left[i] = tr[ls(p)].left[i] == -1 ? tr[rs(p)].left[i] : tr[ls(p)].left[i];

      tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum;
      tr[p].sum += tr[ls(p)].noneed * (tr[rs(p)].r - tr[rs(p)].l + 1);
      if (tr[rs(p)].left[0] != -1)
         tr[p].sum += tr[ls(p)].need0 * (tr[rs(p)].r - tr[rs(p)].left[0] + 1);
      if (tr[rs(p)].left[1] != -1)
         tr[p].sum += tr[ls(p)].need1 * (tr[rs(p)].r - tr[rs(p)].left[1] + 1);
      if (tr[rs(p)].left[2] != -1)
         tr[p].sum += tr[ls(p)].need2 * (tr[rs(p)].r - tr[rs(p)].left[2] + 1);
      if (tr[rs(p)].left[0] != -1 && tr[rs(p)].left[1] != -1)
         tr[p].sum += tr[ls(p)].need01 * (tr[rs(p)].r - std::max(tr[rs(p)].left[0], tr[rs(p)].left[1]) + 1);
      if (tr[rs(p)].left[0] != -1 && tr[rs(p)].left[2] != -1)
         tr[p].sum += tr[ls(p)].need02 * (tr[rs(p)].r - std::max(tr[rs(p)].left[0], tr[rs(p)].left[2]) + 1);
      if (tr[rs(p)].left[1] != -1 && tr[rs(p)].left[2] != -1)
         tr[p].sum += tr[ls(p)].need12 * (tr[rs(p)].r - std::max(tr[rs(p)].left[1], tr[rs(p)].left[2]) + 1);

      tr[p].need0 = tr[rs(p)].need0;
      if (tr[rs(p)].left[0] == -1) {
         tr[p].need0 += tr[ls(p)].need0;
         if (tr[rs(p)].left[1] != -1)
            tr[p].need0 += tr[ls(p)].need01;
         if (tr[rs(p)].left[2] != -1)
            tr[p].need0 += tr[ls(p)].need02;
      }

      tr[p].need1 = tr[rs(p)].need1;
      if (tr[rs(p)].left[1] == -1) {
         tr[p].need1 += tr[ls(p)].need1;
         if (tr[rs(p)].left[0] != -1)
            tr[p].need1 += tr[ls(p)].need01;
         if (tr[rs(p)].left[2] != -1)
            tr[p].need1 += tr[ls(p)].need12;
      }

      tr[p].need2 = tr[rs(p)].need2;
      if (tr[rs(p)].left[2] == -1) {
         tr[p].need2 += tr[ls(p)].need2;
         if (tr[rs(p)].left[0] != -1)
            tr[p].need2 += tr[ls(p)].need02;
         if (tr[rs(p)].left[1] != -1)
            tr[p].need2 += tr[ls(p)].need12;
      }

      tr[p].need01 = tr[rs(p)].need01;
      if (tr[rs(p)].left[0] == -1 && tr[rs(p)].left[1] == -1)
         tr[p].need01 += tr[ls(p)].need01;

      tr[p].need02 = tr[rs(p)].need02;
      if (tr[rs(p)].left[0] == -1 && tr[rs(p)].left[2] == -1)
         tr[p].need02 += tr[ls(p)].need02;

      tr[p].need12 = tr[rs(p)].need12;
      if (tr[rs(p)].left[1] == -1 && tr[rs(p)].left[2] == -1)
         tr[p].need12 += tr[ls(p)].need12;

      tr[p].noneed = tr[ls(p)].noneed + tr[rs(p)].noneed;
      if (tr[rs(p)].left[0] != -1)
         tr[p].noneed += tr[ls(p)].need0;
      if (tr[rs(p)].left[1] != -1)
         tr[p].noneed += tr[ls(p)].need1;
      if (tr[rs(p)].left[2] != -1)
         tr[p].noneed += tr[ls(p)].need2;
      if (tr[rs(p)].left[0] != -1 && tr[rs(p)].left[1] != -1)
         tr[p].noneed += tr[ls(p)].need01;
      if (tr[rs(p)].left[0] != -1 && tr[rs(p)].left[2] != -1)
         tr[p].noneed += tr[ls(p)].need02;
      if (tr[rs(p)].left[1] != -1 && tr[rs(p)].left[2] != -1)
         tr[p].noneed += tr[ls(p)].need12;
   };

   auto pushdown = [&](long long p) {
      tr[p].lazy %= 3;
      if (tr[p].lazy) {
         {
            node old = tr[ls(p)];

            if (tr[p].lazy == 1) {
               tr[ls(p)].left[0] = old.left[2];
               tr[ls(p)].left[1] = old.left[0];
               tr[ls(p)].left[2] = old.left[1];
               tr[ls(p)].need0 = old.need2;
               tr[ls(p)].need1 = old.need0;
               tr[ls(p)].need2 = old.need1;
               tr[ls(p)].need01 = old.need02;
               tr[ls(p)].need02 = old.need12;
               tr[ls(p)].need12 = old.need01;
            }
            if (tr[p].lazy == 2) {
               tr[ls(p)].left[0] = old.left[1];
               tr[ls(p)].left[1] = old.left[2];
               tr[ls(p)].left[2] = old.left[0];
               tr[ls(p)].need0 = old.need1;
               tr[ls(p)].need1 = old.need2;
               tr[ls(p)].need2 = old.need0;
               tr[ls(p)].need01 = old.need12;
               tr[ls(p)].need02 = old.need01;
               tr[ls(p)].need12 = old.need02;
            }
         }

         {
            node old = tr[rs(p)];

            if (tr[p].lazy == 1) {
               tr[rs(p)].left[0] = old.left[2];
               tr[rs(p)].left[1] = old.left[0];
               tr[rs(p)].left[2] = old.left[1];
               tr[rs(p)].need0 = old.need2;
               tr[rs(p)].need1 = old.need0;
               tr[rs(p)].need2 = old.need1;
               tr[rs(p)].need01 = old.need02;
               tr[rs(p)].need02 = old.need12;
               tr[rs(p)].need12 = old.need01;
            }
            if (tr[p].lazy == 2) {
               tr[rs(p)].left[0] = old.left[1];
               tr[rs(p)].left[1] = old.left[2];
               tr[rs(p)].left[2] = old.left[0];
               tr[rs(p)].need0 = old.need1;
               tr[rs(p)].need1 = old.need2;
               tr[rs(p)].need2 = old.need0;
               tr[rs(p)].need01 = old.need12;
               tr[rs(p)].need02 = old.need01;
               tr[rs(p)].need12 = old.need02;
            }
         }

         tr[ls(p)].lazy = (tr[ls(p)].lazy + tr[p].lazy) % 3;
         tr[rs(p)].lazy = (tr[rs(p)].lazy + tr[p].lazy) % 3;
         tr[p].lazy = 0;
      }
   };

   auto build = [&](this auto &&build, long long l, long long r, long long p) {
      tr[p].l = l;
      tr[p].r = r;
      tr[p].lazy = 0;

      if (l == r) {
         tr[p].sum = 0;
         if (a[l] == 0) {
            tr[p].left[1] = tr[p].left[2] = -1;
            tr[p].left[0] = l;
            tr[p].need0 = tr[p].need1 = tr[p].need2 = tr[p].need01 = tr[p].need02 = 0;
            tr[p].need12 = 1;
         } else if (a[l] == 1) {
            tr[p].left[0] = tr[p].left[2] = -1;
            tr[p].left[1] = l;
            tr[p].need0 = tr[p].need1 = tr[p].need2 = tr[p].need01 = tr[p].need12 = 0;
            tr[p].need02 = 1;
         } else if (a[l] == 2) {
            tr[p].left[0] = tr[p].left[1] = -1;
            tr[p].left[2] = l;
            tr[p].need0 = tr[p].need1 = tr[p].need2 = tr[p].need02 = tr[p].need12 = 0;
            tr[p].need01 = 1;
         }
         return;
      }

      long long mid = (l + r) >> 1;
      build(l, mid, ls(p));
      build(mid + 1, r, rs(p));
      update(p);
   };

   auto modify = [&](this auto &&modify, long long l, long long r, long long p) {
      // std::cout << "modify: " << tr[p].l << ' ' << tr[p].r << std::endl;
      if (tr[p].l >= l && tr[p].r <= r) {
         node old = tr[p];
         tr[p].left[0] = old.left[2];
         tr[p].left[1] = old.left[0];
         tr[p].left[2] = old.left[1];
         tr[p].need0 = old.need2;
         tr[p].need1 = old.need0;
         tr[p].need2 = old.need1;
         tr[p].need01 = old.need02;
         tr[p].need02 = old.need12;
         tr[p].need12 = old.need01;
         tr[p].lazy = (tr[p].lazy + 1) % 3;
         return;
      }

      pushdown(p);
      long long mid = (tr[p].l + tr[p].r) >> 1;
      if (l <= mid)
         modify(l, r, ls(p));
      if (mid + 1 <= r)
         modify(l, r, rs(p));
      update(p);
   };

   build(1, n, 1);

   std::cout << tr[1].sum << std::endl;

   while (q--) {
      long long l, r;
      std::cin >> l >> r;
      modify(l, r, 1);

      // for (auto p : tr) {
      //    std::cout << p.l << ' ' << p.r << ' ' << p.sum << ' ' << p.left[0] << ' ' << p.left[1] << ' ' << p.left[2]
      //              << ' ' << p.lazy << std::endl;
      // }
      std::cout << tr[1].sum << std::endl;
   }

   return 0;
}
