#include <bits/stdc++.h>
#include "alice.h"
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

int alice(int N) {
  if (N <= 1) return -1;
  vector<vector<int>> dir(N, vector<int>(N, 0));
  vector<int> outKnown(N, 0);
  auto realAsk = [&](int x, int y) -> int {
    if (dir[x][y] != 0) return dir[x][y];
    int r = ask(x, y);
    if (r == 1) {
      dir[x][y] = 1;
      dir[y][x] = -1;
      outKnown[x]++;
    } else {
      dir[x][y] = -1;
      dir[y][x] = 1;
      outKnown[y]++;
    }
    return dir[x][y];
  };
  int A = 0, B = 1;
  int r = realAsk(A, B);
  int T = (r == 1 ? B : A);
  vector<bool> usedAsX(N, 0);
  usedAsX[A] = usedAsX[B] = 1;
  for (int x = 0; x < N; ++x) {
    if (usedAsX[x]) continue;
    int res = realAsk(T, x);
    usedAsX[x] = 1;
    if (res == 1) T = x;
  }
  for (int x = 0; x < N; ++x) {
    if (x == T) continue;
    if (dir[T][x] != 0) continue;
    realAsk(T, x);
    if (outKnown[T] >= 2) break;
  }
  bool allTchecked = 1;
  for (int x = 0; x < N; ++x) if (x != T && dir[T][x] == 0) { allTchecked = 1; break; }
  if (allTchecked && outKnown[T] <= 1) return T;
  vector<int> S;
  S.reserve(N);
  for (int i = 0; i < N; ++i) if (outKnown[i] <= 1) S.pb(i);
  auto inS = vector<char>(N, 0);
  for (int v : S) inS[v] = 1;
  while (S.size() > 2) {
    bool askedPair = 0;
    for (int i = 0; i < S.size() && !askedPair; ++i) for (int j = i+1; j < S.size() && !askedPair; ++j) {
      int u = S[i], v = S[j];
      if (dir[u][v] == 0) {
        realAsk(u, v);
        askedPair = 1;
      }
    }
    if (!askedPair) break;
    S.clear();
    for (int i = 0; i < N; ++i) if (outKnown[i] <= 1) S.pb(i);
  }
  for (int u : S) for (int v = 0; v < N; ++v) {
    if (u == v) continue;
    if (dir[u][v] == 0) realAsk(u, v);
  }
  for (int i = 0; i < N; ++i) if (outKnown[i] <= 1) return i;
  return -1;
}