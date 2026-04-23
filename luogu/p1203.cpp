#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
   std::ios::sync_with_stdio(false);
   std::cin.tie(nullptr);

   int n;
   std::cin >> n;

   std::string s;
   std::cin >> s;

   s += s;

   int nmax = 0;

   for (int i = 0; i < n * 2; i++) {
      int nl = 0, nr = 0;

      char cur = 'w';
      for (int j = i; j >= 0; j--, nl++) {
         if (s[j] == cur || s[j] == 'w')
            ;
         else if (cur == 'w')
            cur = s[j];
         else
            break;
      }

      cur = 'w';
      for (int j = i + 1; j < n * 2; j++, nr++) {
         if (s[j] == cur || s[j] == 'w')
            ;
         else if (cur == 'w')
            cur = s[j];
         else
            break;
      }

      nmax = std::max(nmax, std::min(n, nl + nr));
   }

   std::cout << nmax << std::endl;

   return 0;
}
