#include <cmath>
#include "artclass.h"
int style(int H, int W, int R[500][500], int G[500][500], int B[500][500]);

using namespace std;

int style(int H, int W, int R[500][500], int G[500][500], int B[500][500]) {
  int ans = 0;
  for (int i = 0; i < H; ++i) {
    for (int j = 0; j < W - 1; ++j) {
      ans += abs(R[i][j] - R[i][j + 1]);
      ans += abs(G[i][j] - G[i][j + 1]);
      ans += abs(B[i][j] - B[i][j + 1]);
    }
  }
  for (int i = 0; i < H - 1; ++i) {
    for (int j = 0; j < W; ++j) {
      ans += abs(R[i][j] - R[i + 1][j]);
      ans += abs(G[i][j] - G[i + 1][j]);
      ans += abs(B[i][j] - B[i + 1][j]);
    }
  }
  double m = 1.0 * ans / (H * (W - 1) + (H - 1) * W);
  if (m <= 9.3) {
    return 4;
  }
  if (m <= 23) {
    return 1;
  }
  if (m <= 63) {
    return 2;
  }
  return 3;
}