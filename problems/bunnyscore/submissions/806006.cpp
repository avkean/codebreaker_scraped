#include <bits/stdc++.h>
#include "bunnyscore.h"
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

static const int MAXN = 1e5;
static const int LOG = 17;

int nxt[MAXN+1][LOG];
stack<int> st;

void init(int N, int Q, int K, int T) {
  for (int i = 1; i <= N; ++i) {
    while (!st.empty() && smaller(i, st.top())) {
      nxt[st.top()][0] = i;
      st.pop();
    }
    st.push(i);
  }
  for (int j = 0; j+1 < LOG; ++j) for (int i = 1; i <= N; ++i) nxt[i][j+1] = nxt[i][j] ? nxt[nxt[i][j]][j] : 0;
}

int query(int l, int r) {
  for (int i = LOG-1; i >= 0; --i) {
    int to = nxt[l][i];
    if (to != 0 && to <= r) l = to;
  }
  return l;
}