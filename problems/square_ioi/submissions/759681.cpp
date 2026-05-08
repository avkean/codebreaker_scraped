#include "square_ioi.h"

int findMaxSquare(int material[SIZE][SIZE], int materialSize) {
  static int dp[SIZE][SIZE];
  int maxsize = 0, ways = 0;
  for (int i = 0; i < materialSize; ++i) {
    for (int j = 0; j < materialSize; ++j) {
      if (material[i][j] == 0) {
        dp[i][j] = 0;
      } else {
        if (i == 0 || j == 0) {
          dp[i][j] = 1;
        } else {
          int a = dp[i-1][j];
          int b = dp[i][j-1];
          int c = dp[i-1][j-1];
          int m = a < b ? a : b;
          if (c < m) m = c;
          dp[i][j] = 1+m;
        }
      }
      if (dp[i][j] > maxsize) {
        maxsize = dp[i][j];
        ways = 1;
      } else if (dp[i][j] == maxsize && maxsize > 0) ways++;
    }
  }
  return maxsize*ways;
} 