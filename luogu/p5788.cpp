#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);
   std::cout.tie(nullptr);

   int n;
   std::cin >> n;
   std::vector<int> a(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> a[i];
   std::vector<int> ans(n + 1);

   std::stack<int> s;
   for (int i = 1; i <= n; i++) {
      while (!s.empty() && a[s.top()] < a[i]) {
         ans[s.top()] = i;
         s.pop();
      }
      s.push(i);
   }

   for (int i = 1; i <= n; i++)
      std::cout << ans[i] << ' ';
   std::cout << std::endl;

   return 0;
}
