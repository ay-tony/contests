#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <vector>

int main() {
   int t;
   std::cin >> t;
   while (t--) {
      int n, m;
      std::cin >> n >> m;
      std::vector<std::string> mp(n + 1);
      for (int i = 1; i <= n; i++) {
         std::cin >> mp[i];
         mp[i] = ' ' + mp[i];
      }

      std::vector<std::vector<std::vector<int>>> dp(
         n + 1, std::vector<std::vector<int>>(m + 1, std::vector<int>(3, 0x3f3f3f3f)));
      std::queue<std::tuple<int, int, int>> q;

      std::pair<int, int> end;
      for (int i = 1; i <= n; i++)
         for (int j = 1; j <= m; j++)
            if (mp[i][j] == 'X' && q.empty()) {
               if (mp[i + 1][j] == 'X') {
                  dp[i][j][2] = 0;
                  q.push({i, j, 2});
               } else if (mp[i][j + 1] == 'X') {
                  dp[i][j][1] = 0;
                  q.push({i, j, 1});
               } else {
                  dp[i][j][0] = 0;
                  q.push({i, j, 0});
               }
            } else if (mp[i][j] == 'O')
               end = {i, j};

      int ans = -1;
      while (!q.empty()) {
         auto [x, y, u] = q.front();
         q.pop();

         if (u == 0) {
            if (x - 2 >= 1 && mp[x - 2][y] != '#' && mp[x - 1][y] != '#' && dp[x - 2][y][2] > dp[x][y][u] + 1) {
               dp[x - 2][y][2] = dp[x][y][u] + 1;
               q.push({x - 2, y, 2});
            }
            if (x + 2 <= n && mp[x + 2][y] != '#' && mp[x + 1][y] != '#' && dp[x + 1][y][2] > dp[x][y][u] + 1) {
               dp[x + 1][y][2] = dp[x][y][u] + 1;
               q.push({x + 1, y, 2});
            }
            if (y - 2 >= 1 && mp[x][y - 2] != '#' && mp[x][y - 1] != '#' && dp[x][y - 2][1] > dp[x][y][u] + 1) {
               dp[x][y - 2][1] = dp[x][y][u] + 1;
               q.push({x, y - 2, 1});
            }
            if (y + 2 <= m && mp[x][y + 2] != '#' && mp[x][y + 1] != '#' && dp[x][y + 1][1] > dp[x][y][u] + 1) {
               dp[x][y + 1][1] = dp[x][y][u] + 1;
               q.push({x, y + 1, 1});
            }
         } else if (u == 1) {
            if (y - 1 >= 1 && mp[x][y - 1] != '#' && mp[x][y - 1] != 'E' && dp[x][y - 1][0] > dp[x][y][u] + 1) {
               dp[x][y - 1][0] = dp[x][y][u] + 1;
               q.push({x, y - 1, 0});
            }
            if (y + 2 <= m && mp[x][y + 2] != '#' && mp[x][y + 2] != 'E' && dp[x][y + 2][0] > dp[x][y][u] + 1) {
               dp[x][y + 2][0] = dp[x][y][u] + 1;
               q.push({x, y + 2, 0});
            }
            if (x - 1 >= 1 && mp[x - 1][y] != '#' && mp[x - 1][y + 1] != '#' && dp[x - 1][y][1] > dp[x][y][u] + 1) {
               dp[x - 1][y][1] = dp[x][y][u] + 1;
               q.push({x - 1, y, 1});
            }
            if (x + 1 <= n && mp[x + 1][y] != '#' && mp[x + 1][y + 1] != '#' && dp[x + 1][y][1] > dp[x][y][u] + 1) {
               dp[x + 1][y][1] = dp[x][y][u] + 1;
               q.push({x + 1, y, 1});
            }
         } else if (u == 2) {
            if (y - 1 >= 1 && mp[x][y - 1] != '#' && mp[x + 1][y - 1] != '#' && dp[x][y - 1][2] > dp[x][y][u] + 1) {
               dp[x][y - 1][2] = dp[x][y][u] + 1;
               q.push({x, y - 1, 2});
            }
            if (y + 1 <= m && mp[x][y + 1] != '#' && mp[x + 1][y + 1] != '#' && dp[x][y + 1][2] > dp[x][y][u] + 1) {
               dp[x][y + 1][2] = dp[x][y][u] + 1;
               q.push({x, y + 1, 2});
            }
            if (x - 1 >= 1 && mp[x - 1][y] != '#' && mp[x - 1][y] != 'E' && dp[x - 1][y][0] > dp[x][y][u] + 1) {
               dp[x - 1][y][0] = dp[x][y][u] + 1;
               q.push({x - 1, y, 0});
            }
            if (x + 2 <= n && mp[x + 2][y] != '#' && mp[x + 2][y] != 'E' && dp[x + 2][y][0] > dp[x][y][u] + 1) {
               dp[x + 2][y][0] = dp[x][y][u] + 1;
               q.push({x + 2, y, 0});
            }
         }

         if (dp[end.first][end.second][0] != 0x3f3f3f3f) {
            ans = dp[end.first][end.second][0];
            break;
         }
      }
      std::printf("%d\n", ans);
   }
   return 0;
}
