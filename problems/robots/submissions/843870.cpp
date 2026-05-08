#include <bits/stdc++.h>
#include "robots.h"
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

int putaway(int A, int B, int T, int X[], int Y[], int W[], int S[]) {
	int n = T;
  vector<pair<int, int>> toys(n);
  for (int i = 0; i < n; ++i) toys[i] = {W[i], S[i]};
  vector<int> weak(A), small(B);
  for (int i = 0; i < A; ++i) weak[i] = X[i];
  for (int i = 0; i < B; ++i) small[i] = Y[i];
  sort(toys.begin(), toys.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
    if (a.fr != b.fr) return a.fr < b.fr;
    return a.sc < b.sc;
  });
  sort(weak.begin(), weak.end());
  sort(small.begin(), small.end());
  ll maxweak = (A > 0) ? weak.back() : LLONG_MIN;
  ll maxsmall = (B > 0) ? small.back() : LLONG_MIN;
  for (int i = 0; i < n; ++i) {
    ll w = toys[i].fr, s = toys[i].sc;
    if (!(maxweak > w || maxsmall > s)) return -1;
  }
  auto can = [&](int m) -> bool {
    int p = 0;
    priority_queue<int> maxsizes;
    for (int cap : weak) {
      while (p < n && toys[p].fr < cap) {
        maxsizes.push(toys[p].sc);
        p++;
      }
      int t = m;
      while (!maxsizes.empty() && t > 0) {
        maxsizes.pop();
        t--;
      }
    }
    priority_queue<int, vector<int>, greater<int>> minsizes;
    while (!maxsizes.empty()) {
      minsizes.push(maxsizes.top());
      maxsizes.pop();
    }
    while (p < n) {
      minsizes.push(toys[p].sc);
      p++;
    }
    for (int cap : small) {
      int t = m;
      while (!minsizes.empty() && t > 0 && minsizes.top() < cap) {
        minsizes.pop();
        t--;
      }
    }
    return minsizes.empty();
  };
  int lo = -1, hi = n+1;
  while (lo + 1 < hi) {
    int mid = lo + (hi - lo) / 2;
    if (can(mid)) hi = mid;
    else lo = mid;
  }
  if (hi == n+1) return -1;
  return hi;
}