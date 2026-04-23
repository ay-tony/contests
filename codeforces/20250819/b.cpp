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
      int n;
      long long px, py, qx, qy;
      cin >> n >> px >> py >> qx >> qy;
      vector<int> a(n);
      for (auto &v : a)
         cin >> v;

      sort(a.begin(), a.end());

      long long nmax = a[n - 1];
      long long nmin = 0;
      for (int i = 0; i < n - 1; i++)
         nmin += a[i];

      long long dis2 = (px - qx) * (px - qx) + (py - qy) * (py - qy);
      if (nmin >= nmax) {
         if (dis2 <= (nmax + nmin) * (nmax + nmin))
            cout << "YES\n";
         else
            cout << "NO\n";
      } else {
         if (dis2 >= (nmax - nmin) * (nmax - nmin) &&
             dis2 <= (nmax + nmin) * (nmax + nmin))
            cout << "YES\n";
         else
            cout << "NO\n";
      }
   }

   return 0;
}
