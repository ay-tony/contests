#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int n, k;
   std::cin >> n >> k;
   std::vector<int> a(n + 1);
   for (int i = 1; i <= n; i++)
      std::cin >> a[i];

   std::deque<int> q;
   for (int i = 1; i <= n; i++) {
      while (!q.empty() && a[q.back()] >= a[i])
         q.pop_back();
      q.push_back(i);
      if (i - q.front() >= k)
         q.pop_front();
      if (i >= k)
         std::cout << a[q.front()] << ' ';
   }
   std::cout << std::endl;

   q.clear();
   for (int i = 1; i <= n; i++) {
      while (!q.empty() && a[q.back()] <= a[i])
         q.pop_back();
      q.push_back(i);
      if (i - q.front() >= k)
         q.pop_front();
      if (i >= k)
         std::cout << a[q.front()] << ' ';
   }
   std::cout << std::endl;

   return 0;
}
