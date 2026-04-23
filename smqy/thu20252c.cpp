#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n;
   std::cin >> n;
   std::vector<int> fa(n + 1), t(n + 1), w(n + 1);
   std::vector<std::vector<int>> son(n + 1);
   for (int i = 2; i <= n; i++) {
      std::cin >> fa[i];
      son[fa[i]].push_back(i);
   }
   for (int i = 1; i <= n; i++)
      std::cin >> t[i];
   std::ranges::sort(t);
   for (int i = 1; i <= n; i++)
      std::cin >> w[i];

   bool tactic1 = true, tactic2 = true;
   for (int i = 2; i <= n; i++) {
      if (fa[i] != i - 1)
         tactic1 = false;
      if (fa[i] != 1)
         tactic2 = false;
   }

   if (tactic1) {
      for (int i = 2; i <= n; i++)
         w[i] = std::min(w[i], w[i - 1]);
      std::ranges::sort(w);
      int ans = 0;
      for (int i = 1; i <= n; i++)
         ans = std::max(ans, t[i] - w[i]);
      std::cout << ans << std::endl;
   } else if (tactic2) {
      if (w[1] < t[n])
         std::cout << t[n] - w[1] << std::endl;
      else {
         for (int i = 2; i <= n; i++)
            w[i] = std::min(w[i], w[1]);
         std::ranges::sort(w);
         std::vector<int> tmp;
         for (int i = 1; i < n; i++)
            if (w[i] < t[i])
               tmp.push_back(i);
         if (tmp.size() == 1)
            std::cout << t[tmp[0]] - w[tmp[0]] << std::endl;
         else if (tmp.size() == 0)
            std::cout << 0 << std::endl;
         else
            std::cout << t[tmp.back()] - w[tmp[0]] << std::endl;
      }
   } else {
      auto check = [&](int k) -> bool {
         for (int i = 1; i <= n; i++) {
            std::vector<int> lim(n + 1);
            std::vector wp(w);
            wp[i] += k;

            auto dfs = [&](this auto &&dfs, int cur) -> void {
               if (cur != 1)
                  lim[cur] = std::min(lim[fa[cur]], wp[cur]);
               else
                  lim[cur] = wp[cur];
               for (auto s : son[cur])
                  dfs(s);
            };
            dfs(1);

            std::ranges::sort(lim);
            bool flag = true;
            for (int j = 1; j <= n; j++)
               if (lim[j] < t[j]) {
                  flag = false;
                  break;
               }
            if (flag)
               return true;
         }
         return false;
      };

      int l = -1, r = n + 1;
      while (l + 1 < r) {
         int mid = (l + r) >> 1;
         if (check(mid))
            r = mid;
         else
            l = mid;
      }
      std::cout << r << std::endl;
   }

   return 0;
}
