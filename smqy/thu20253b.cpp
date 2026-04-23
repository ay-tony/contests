#include <algorithm>
#include <iostream>
#include <vector>

int main() {
   int n, m;
   std::cin >> n >> m;
   std::vector<int> a(n + m + 3);
   a[0] = 1;
   for (int i = 1; i <= n; i++)
      a[i] = 1;
   for (int i = n + 2; i <= n + m + 1; i++)
      a[i] = 2;
   a[n + m + 2] = 2;

   int space = n + 1;
   std::vector<int> q;
   bool is1 = true;

   auto move = [&](int x) {
      q.push_back(x);
      std::swap(a[x], a[space]);
      space = x;

      // std::cout << "move: " << x << std::endl;
      // for (int i = 1; i <= n + m + 1; i++)
      //    std::cout << a[i] << ' ';
      // std::cout << std::endl;
   };

   while (true) {
      if (is1) {
         if (a[space - 1] == 1 && a[space + 1] == 1)
            move(space - 1);
         else if (a[space - 1] == 2 && a[space + 1] == 2)
            move(space + 1);
         else if (space == n + m + 1)
            move(space - 1);
         else if (space == 1)
            move(space + 1);
         else if (a[space - 1] == a[space - 2])
            move(space - 1);
         else
            move(space + 1);
      } else {
         if (space + 2 <= n + m + 1 && a[space + 1] != a[space + 2])
            while (space + 2 <= n + m + 1 && a[space + 1] != a[space + 2])
               move(space + 2);
         else if (space - 2 >= 1 && a[space - 1] != a[space - 2])
            while (space - 2 >= 1 && a[space - 1] != a[space - 2])
               move(space - 2);
         else
            break;
      }
      is1 ^= 1;
   }

   std::cout << q.size() << std::endl;
   for (auto o : q)
      std::cout << o << ' ';
   std::cout << std::endl;

   return 0;
}
