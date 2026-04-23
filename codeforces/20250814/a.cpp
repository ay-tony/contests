#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   int t;
   cin >> t;
   while (t--) {
      string s;
      cin >> s;

      string ret;
      for (auto c : s)
         if (c == 'T')
            ret.push_back(c);
      for (auto c : s)
         if (c != 'T')
            ret.push_back(c);
      cout << ret << '\n';
   }

   return 0;
}
