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

const int N = 200010;
int n, t, tot, root, num, ta, tb, cnt;
int head[N], to[N], nt[N], fa[N], p[N], mx[N], siz[N], vis[N], A[N], B[N], zhan[N];
ll dep[N], q[N], l[N], f[N];

void add(int f, int t) {
  to[++tot] = t;
  nt[tot] = head[f];
  head[f] = tot;
}

int my(int a, int b) {
  return dep[a] - l[a] > dep[b] - l[b];
}

void groot(int x, int fa) {
  siz[x] = 1;
  mx[x] = 0;
  for (int i = head[x]; i; i = nt[i]) if (!vis[to[i]] && to[i] != fa) {
    groot(to[i], x);
    siz[x] += siz[to[i]];
    mxto(mx[x], siz[to[i]]);
  }
  mxto(mx[x], num-siz[x]);
  if (mx[x] < mx[root]) root = x;
}

void fill(int x, int fa) {
  B[++tb] = x;
  for (int i = head[x]; i; i = nt[i]) if (!vis[to[i]] && to[i] != fa) fill(to[i], x);
}

double slope(int x, int y) {
  return (double)(f[x] - f[y]) / (dep[x] - dep[y]);
}

void update(int x) {
  if (!cnt) return;
  int l = 1, r = cnt-1, mid, pos = cnt;
  while (l <= r) {
    mid = (l + r) >> 1;
    if (slope(zhan[mid], zhan[mid+1]) < p[x]) {
      pos = mid;
      r = mid-1;
    } else l = mid+1;
  }
  mnto(f[x], f[zhan[pos]] - dep[zhan[pos]] * p[x] + q[x]);
}

void solve(int x) {
  int rt;
  num = siz[x];
  root = 0;
  groot(x, 0);
  rt = root;
  vis[root] = 1;
  if (x != rt) {
    siz[x] -= siz[root];
    solve(x);
  }
  ta = tb = cnt = 0;
  A[++ta] = rt;
  for (int i = rt; i != x; i = fa[i]) {
    if (dep[rt] - l[rt] <= dep[fa[i]]) mnto(f[rt], f[fa[i]] - dep[fa[i]] * p[rt] + q[rt]);
    A[++ta] = fa[i];
  }
  for (int i = head[rt]; i; i = nt[i]) if (!vis[to[i]] && to[i] != fa[rt]) fill(to[i], rt);
  sort(B+1, B+1+tb, my);
  int now = 1;
  for (int i = 1; i <= ta; ++i) {
    while (now <= tb && dep[A[i]] < dep[B[now]] - l[B[now]]) update(B[now++]);
    while (cnt > 1 && slope(zhan[cnt-1], zhan[cnt]) <= slope(zhan[cnt], A[i])) --cnt;
    zhan[++cnt] = A[i];
  }
  while (now <= tb) update(B[now++]);
  for (int i = head[rt]; i; i = nt[i]) if (!vis[to[i]]) solve(to[i]);
}

int main() {
  cin >> n >> t;
  for (int i = 2; i <= n; ++i) {
    scanf("%d%lld%d%lld%lld", &fa[i], &dep[i], &p[i], &q[i], &l[i]);
    dep[i] += dep[fa[i]];
    q[i] += dep[i] * p[i];
    add(fa[i], i);
  }
  setval(f, 0x3f);
  f[1] = 0;
  mx[0] = 1 << 30;
  siz[1] = n;
  solve(1);
  for (int i = 2; i <= n; ++i) printf("%lld\n", f[i]);
}