#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  int n, m, K;
  cin >> n >> m >> K;
  int grid[n][m];
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> grid[i][j];
    }
  }
  
  vector<uint64_t> dp[n][m];
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (i == 0 && j == 0) {
        dp[i][j].push_back(grid[i][j]);
      } else if (i == 0) {
        dp[i][j].push_back(grid[i][j] + dp[i][j-1][0]);
      } else if (j == 0) {
        dp[i][j].push_back(grid[i][j] + dp[i-1][j][0]);
      } else {
        dp[i-1][j-1].clear();
        dp[i-1][j-1].shrink_to_fit();

        int topIdx = 0, leftIdx = 0;
        while (topIdx + leftIdx < K && topIdx < dp[i-1][j].size() && leftIdx < dp[i][j-1].size()) {
          if (dp[i-1][j][topIdx] > dp[i][j-1][leftIdx]) {
            dp[i][j].push_back(grid[i][j] + dp[i-1][j][topIdx]);
            topIdx++;
          } else {
            dp[i][j].push_back(grid[i][j] + dp[i][j-1][leftIdx]);
            leftIdx++;
          }
        }

        while (topIdx + leftIdx < K && topIdx < dp[i-1][j].size()) {
          dp[i][j].push_back(grid[i][j] + dp[i-1][j][topIdx]);
          topIdx++;
        }

        while (topIdx + leftIdx < K && leftIdx < dp[i][j-1].size()) {
          dp[i][j].push_back(grid[i][j] + dp[i][j-1][leftIdx]);
          leftIdx++;
        }
      }
    }
  }

  cout << dp[n-1][m-1][K-1];
}
