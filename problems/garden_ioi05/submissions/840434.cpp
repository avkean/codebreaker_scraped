#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

const int INF = 1e9;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int L, W;
  cin >> L >> W;
  int n, k;
  cin >> n >> k;
  vector<vector<int>> grid(L+1, vector<int>(W+1, 0));
  for (int i = 0; i < n; ++i) {
    int lx, wy;
    cin >> lx >> wy;
    grid[lx][wy]++;
  }
  vector<vector<int>> colPref(L+1, vector<int>(W+1, 0));
  for (int x = 1; x <= L; ++x) for (int y = 1; y <= W; ++y) colPref[x][y] = colPref[x][y-1] + grid[x][y];
  vector<int> bestRectByEnd(L+1, INF), bestRectByStart(L+1, INF), bestEndAt(W+1, INF);
  int runningMinVertical = INF, answer = INF;
  for (int y1 = 1; y1 <= W; ++y1) {
    if (y1 >= 2) mnto(runningMinVertical, bestEndAt[y1-1]);
    vector<int> colCounts(L+1, 0);
    for (int y2 = y1; y2 <= W; ++y2) {
      for (int x = 1; x <= L; ++x) colCounts[x] = colPref[x][y2] - colPref[x][y1-1];
      int left = 1, sum = 0, minRectInStrip = INF;
      vector<int> bestEndingPrefix(L+1, INF);
      for (int r = 1; r <= L; ++r) {
        sum += colCounts[r];
        while (left <= r && sum > k) {
          sum -= colCounts[left];
          ++left;
        }
        bestEndingPrefix[r] = bestEndingPrefix[r-1];
        if (sum == k) {
          int t = left;
          while (t <= r && colCounts[t] == 0) {
            int lpos = t, rpos = r, width = rpos - lpos + 1, height = y2 - y1 + 1, p = 2 * (width + height);
            mnto(bestRectByEnd[rpos], p);
            mnto(bestRectByStart[lpos], p);
            mnto(minRectInStrip, p);
            if (lpos >= 2 && bestEndingPrefix[lpos-1] < INF) mnto(answer, p + bestEndingPrefix[lpos - 1]);
            if (runningMinVertical < INF) mnto(answer, p + runningMinVertical);
            mnto(bestEndingPrefix[r], p);
            ++t;
          }
          if (t <= r) {
            int lpos = t, rpos = r, width = rpos - lpos + 1, height = y2 - y1 + 1, p = 2 * (width + height);
            mnto(bestRectByEnd[rpos], p);
            mnto(bestRectByStart[lpos], p);
            mnto(minRectInStrip, p);
            if (lpos >= 2 && bestEndingPrefix[lpos-1] < INF) mnto(answer, p + bestEndingPrefix[lpos - 1]);
            if (runningMinVertical < INF) mnto(answer, p + runningMinVertical);
            mnto(bestEndingPrefix[r], p);
          }
        }
      }
      if (minRectInStrip < INF) mnto(bestEndAt[y2], minRectInStrip);
    }
  }
  vector<int> bestLeft(L+1, INF), bestRight(L+2, INF);
  for (int i = 1; i <= L; ++i) bestLeft[i] = min(bestLeft[i-1], bestRectByEnd[i]);
  for (int i = L; i >= 1; --i) bestRight[i] = min(bestRight[i+1], bestRectByStart[i]);
  for (int split = 1; split <= L-1; ++split) if (bestLeft[split] < INF && bestRight[split+1] < INF) mnto(answer, bestLeft[split] + bestRight[split + 1]);
  if (answer == INF) cout << "NO";
  else cout << answer;
}