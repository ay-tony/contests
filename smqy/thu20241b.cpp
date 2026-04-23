#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   long long n, m;
   std::cin >> n >> m;

   std::vector<long long> id(n + 1);
   for (long long i = 1; i <= n; i++)
      id[i] = i;
   std::vector<std::deque<std::pair<long long, long long>>> stk(n + 1);
   std::vector<bool> is_top_front(n + 1, true);
   std::vector<long long> sum(n + 1);

   auto push = [&](long long i, long long cnt, long long val) {
      if (is_top_front[i])
         stk[id[i]].push_front({cnt, val});
      else
         stk[id[i]].push_back({cnt, val});
   };

   auto pop = [&](long long i) {
      if (is_top_front[i])
         stk[id[i]].pop_front();
      else
         stk[id[i]].pop_back();
   };

   auto top = [&](long long i) -> std::pair<long long, long long> & {
      if (is_top_front[i])
         return stk[id[i]].front();
      else
         return stk[id[i]].back();
   };

   while (m--) {
      long long opt, x, y, w, c;
      std::cin >> opt;
      if (opt == 1) {
         std::cin >> x >> w >> c;
         push(x, c, w);
         sum[x] += c * w;
         std::cout << sum[x] << std::endl;
      } else if (opt == 2) {
         std::cin >> x >> c;
         long long s = 0;

         while (c > top(x).first) {
            s += top(x).first * top(x).second;
            c -= top(x).first;
            pop(x);
         }
         s += c * top(x).second;
         top(x).first -= c;
         if (top(x).first == 0)
            pop(x);

         sum[x] -= s;
         std::cout << s << std::endl;
      } else {
         std::cin >> x >> y;

         if (stk[id[x]].size() <= stk[id[y]].size()) {
            while (!stk[id[x]].empty()) {
               auto t = top(x);
               pop(x);
               push(y, t.first, t.second);
            }
         } else {
            while (!stk[id[y]].empty()) {
               auto t = top(y);
               pop(y);
               push(x, t.first, t.second);
            }
            std::swap(id[x], id[y]);
            is_top_front[y] = is_top_front[x] ^ true;
         }

         sum[y] += sum[x];
         sum[x] = 0;
         std::cout << sum[y] << std::endl;
      }
   }
   return 0;
}
