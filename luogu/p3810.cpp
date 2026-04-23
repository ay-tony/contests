#include <algorithm>
#include <iostream>
#include <vector>

// 定义结构体，方便管理和随排序移动
struct Node {
   int a, b, c, cnt, ans;
};

int main() {
   int n, k;
   if (!(std::cin >> n >> k))
      return 0;

   std::vector<Node> v(n);
   for (int i = 0; i < n; i++) {
      std::cin >> v[i].a >> v[i].b >> v[i].c;
      v[i].cnt = 1;
      v[i].ans = 0;
   }

   // 第一维排序：a 为第一关键字，b 为第二，c 为第三
   std::sort(v.begin(), v.end(), [](const Node &x, const Node &y) {
      if (x.a != y.a)
         return x.a < y.a;
      if (x.b != y.b)
         return x.b < y.b;
      return x.c < y.c;
   });

   // 去重：处理三维完全相同的元素
   std::vector<Node> v2;
   for (int i = 0; i < n; i++) {
      if (!v2.empty() && v[i].a == v2.back().a && v[i].b == v2.back().b && v[i].c == v2.back().c) {
         v2.back().cnt++;
      } else {
         v2.push_back(v[i]);
      }
   }

   std::vector<int> bit(k + 1, 0);
   auto lb = [](int x) { return x & -x; };
   auto add = [&](int key, int val) {
      for (; key <= k; key += lb(key))
         bit[key] += val;
   };
   auto query = [&](int key) {
      int res = 0;
      for (; key > 0; key -= lb(key))
         res += bit[key];
      return res;
   };

   // CDQ 分治
   auto cdq = [&](this auto &&cdq, int l, int r) -> void {
      if (l == r)
         return;
      int mid = (l + r) >> 1;
      cdq(l, mid);
      cdq(mid + 1, r);

      // 按 b 维排序。注意：这里只对左右子区间内部排序，保证左区间的 a 依然全 <= 右区间的 a
      auto cmpB = [](const Node &x, const Node &y) {
         if (x.b != y.b)
            return x.b < y.b;
         return x.c < y.c;
      };
      std::sort(v2.begin() + l, v2.begin() + mid + 1, cmpB);
      std::sort(v2.begin() + mid + 1, v2.begin() + r + 1, cmpB);

      // 双指针计算贡献
      int i = l;
      for (int j = mid + 1; j <= r; j++) {
         while (i <= mid && v2[i].b <= v2[j].b) {
            add(v2[i].c, v2[i].cnt);
            i++;
         }
         v2[j].ans += query(v2[j].c);
      }

      // 及时清空树状数组（不能直接 memset，会超时）
      for (int k_ptr = l; k_ptr < i; k_ptr++) {
         add(v2[k_ptr].c, -v2[k_ptr].cnt);
      }
   };

   cdq(0, (int)v2.size() - 1);

   // 统计结果
   std::vector<int> res(n, 0);
   for (const auto &node : v2) {
      // 最终等级 = CDQ计算的外部贡献 + 同类元素的内部贡献 (cnt-1)
      res[node.ans + node.cnt - 1] += node.cnt;
   }

   for (int i = 0; i < n; i++) {
      std::cout << res[i] << "\n";
   }

   return 0;
}
