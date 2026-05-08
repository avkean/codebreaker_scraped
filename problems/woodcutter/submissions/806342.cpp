#include <bits/stdc++.h>
#include "woodcutter.h"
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

static set<int> hcuts, vcuts;
static multiset<int> hgaps, vgaps;

void init(int W, int H) {
  hcuts.clear();
  vcuts.clear();
  hgaps.clear();
  vgaps.clear();
  hcuts.insert(0);
  hcuts.insert(H);
  hgaps.insert(H);
  vcuts.insert(0);
  vcuts.insert(W);
  vgaps.insert(W);
}

ll horizontal_cut(int X) {
  auto it = hcuts.lower_bound(X);
  int R = *it;
  int L = *prev(it);
  auto old = hgaps.find(R-L);
  hgaps.erase(old);
  hgaps.insert(X-L);
  hgaps.insert(R-X);
  hcuts.insert(X);
  ll maxH = *hgaps.rbegin();
  ll maxV = *vgaps.rbegin();
  return maxH * maxV;
}

ll vertical_cut(int Y) {
  auto it = vcuts.lower_bound(Y);
  int R = *it;
  int L = *prev(it);
  auto old = vgaps.find(R-L);
  vgaps.erase(old);
  vgaps.insert(Y-L);
  vgaps.insert(R-Y);
  vcuts.insert(Y);
  ll maxH = *hgaps.rbegin();
  ll maxV = *vgaps.rbegin();
  return maxH * maxV;
}