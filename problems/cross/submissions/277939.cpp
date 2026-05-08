#include <bits/stdc++.h>
using namespace std;

int main() {
  int h, w;
  cin >> h >> w;
  int a[h][w];
  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      cin >> a[i][j];
    }
  }

  uint64_t tl[h][w], tr[h][w], bl[h][w], br[h][w];
  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      tl[i][j] = 0;

      if (i > 0) {
        tl[i][j] = tl[i-1][j];
      }
      if (j > 0) {
        tl[i][j] = max(tl[i][j-1], tl[i][j]);
      }

      tl[i][j] += a[i][j];
    }
  }

  for (int i = 0; i < h; i++) {
    for (int j = w-1; j >= 0; j--) {
      tr[i][j] = 0;

      if (i > 0) {
        tr[i][j] = tr[i-1][j];
      }
      if (j < w-1) {
        tr[i][j] = max(tr[i][j+1], tr[i][j]);
      }

      tr[i][j] += a[i][j];
    }
  }

  for (int i = h-1; i >= 0; i--) {
    for (int j = 0; j < w; j++) {
      bl[i][j] = 0;

      if (i < h-1) {
        bl[i][j] = bl[i+1][j];
      }
      if (j > 0) {
        bl[i][j] = max(bl[i][j-1], bl[i][j]);
      }

      bl[i][j] += a[i][j];
    }
  }

  for (int i = h-1; i >= 0; i--) {
    for (int j = w-1; j >= 0; j--) {
      br[i][j] = 0;

      if (i < h-1) {
        br[i][j] = br[i+1][j];
      }
      if (j < w-1) {
        br[i][j] = max(br[i][j+1], br[i][j]);
      }

      br[i][j] += a[i][j];
    }
  }

  uint64_t maxApples = 0;
  // cross point cannot be at an edge square
  // because if it is, then there will be at least one more cross point
  for (int i = 1; i < h-1; i++) {
    for (int j = 1; j < w-1; j++) {
      maxApples = max(
        maxApples,
        a[i][j] + max(
          tl[i][j-1] + tr[i-1][j] + bl[i+1][j] + br[i][j+1],
          tl[i-1][j] + tr[i][j+1] + bl[i][j-1] + br[i+1][j]
        )
      );
    }
  }

  cout << maxApples;
}
