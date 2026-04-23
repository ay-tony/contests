#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> p(n);
    for (auto &v : p)
      cin >> v;

    int l{0}, r{n - 1}, prev(0);
    while (r - l >= 1) {
      char op1, op2;
      if (p[l] < p[r]) {
        if (prev < p[l]) {
          op1 = 'R';
          op2 = 'L';
        } else {
          op1 = 'L';
          op2 = 'R';
        }
      } else {
        if (prev < p[r]) {
          op1 = 'L';
          op2 = 'R';
        } else {
          op1 = 'R';
          op2 = 'L';
        }
      }

      if (op2 == 'L')
        prev = p[l];
      else
        prev = p[r];

      l++;
      r--;
      putchar(op1);
      putchar(op2);
    }
    if (l == r)
      putchar('L');
    putchar('\n');
  }

  return 0;
}
