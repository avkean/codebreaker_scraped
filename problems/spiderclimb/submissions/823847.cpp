#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef __int128_t lll;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

const int N = 2e5+5;
const ll INF = 1e18;
int n, q, tim, cnt;
vector<pair<int, int>> A[N];
vector<tuple<int, int, int>> B[N];
int Gm, Gh[N], Gv[N<<1], Gnxt[N<<1], qu[N], qv[N], qk[N], ql[N], qr[N], a[N], f[N], sz[N], son[N], top[N], dfn[N], id[N], lsz[N], rk[N], pre[N];
ll Gw[N<<1], d[N], ans[N], bns[N], nd[N], cd[N];
pair<int, ll> cl[35][N], cm[35][N], cr[35][N];
template<class T1, class T2> inline pair<T1, T2>operator+(const pair<T1, T2> &A, const pair<T1, T2> &B) {
  return make_pair(A.fr + B.fr, A.sc + B.sc);
}
template<class T1, class T2> inline pair<T1, T2>operator-(const pair<T1, T2> &A, const pair<T1, T2> &B) {
  return make_pair(A.fr - B.fr, A.sc - B.sc);
}
template<class T1, class T2> inline lll cross(const pair<T1, T2> &A, const pair<T1, T2> &B) {
  return (lll)A.fr * B.sc - (lll)B.fr * A.sc;
}
inline void add(const int &u, const int &v, const ll &w) {
  Gv[++Gm] = v;
  Gw[Gm] = w;
  Gnxt[Gm] = Gh[u];
  Gh[u] = Gm;
  Gv[++Gm] = u;
  Gw[Gm] = w;
  Gnxt[Gm] = Gh[v];
  Gh[v] = Gm;
}
inline void dfs1(int u, int fa) {
  f[u] = fa;
  sz[u] = 1;
  son[u] = 0;
  for (int i = Gh[u], v; v = Gv[i]; i = Gnxt[i]) if (v != fa) {
    d[v] = d[u] + Gw[i];
    dfs1(v, u);
    sz[u] += sz[v];
    sz[v] > sz[son[u]] ? son[u] = v : 0;
  }
}
inline void dfs2(int u, int tp) {
  dfn[u] = ++tim;
  top[u] = tp;
  if (son[u]) dfs2(son[u], tp);
  for (int i = Gh[u], v; v = Gv[i]; i = Gnxt[i]) if (v != f[u] && v != son[u]) dfs2(v, v);
}
inline void insq(int id) {
  int u = qu[id], v = qv[id];
  bns[id] = d[u] + d[v];
  for (; top[u] != top[v]; u = f[top[u]]) {
    if (dfn[top[u]] < dfn[top[v]]) swap(u, v);
    B[top[u]].pb({id, top[u], u});
  }
  if (dfn[u] > dfn[v]) swap(u, v);
  B[top[u]].pb({id, u, v});
  bns[id] -= 2 * d[u];
  for (v = f[top[v]]; v; v = f[top[v]]) B[top[v]].pb({id, v, ~u});
}
inline void push(pair<int, ll> *A, int &nl, const pair<int, ll> &X) {
  if (nl && A[nl-1].fr == X.fr) {
    if (A[nl-1].sc <= X.sc) return;
    --nl;
  }
  for (; nl > 1 && cross(X - A[nl-1], A[nl-1] - A[nl-2]) <= 0; --nl);
  A[nl++] = X;
}
inline ll F(const pair<int, ll> &A, const int &k) {
  return (ll)A.fr * k + A.sc;
}
inline void Build(int v, int id) {
  int p = pre[id], nl = 0;
  for (int i = 0; i < lsz[id]; ++i) push(cm[v] + p, nl, make_pair(a[rk[p+i]], 2 * (d[rk[p+i]] - nd[id])));
  for (int i = 0; i < nl; ++i) {
    cl[v][p+i] = make_pair(cm[v][p+i].fr, cm[v][p+i].sc - 2*nd[id]);
    cr[v][p+i] = make_pair(cm[v][p+i].fr, cm[v][p+i].sc + 2*nd[id]);
  }
  if (nl != lsz[id]) cl[v][p+nl] = cm[v][p+nl] = cr[v][p+nl] = make_pair(0, 0);
}
inline void Merge(pair<int, ll> *A, int An, pair<int, ll> *B, int Bn, pair<int, ll> *C) {
  int nl = 0;
  for (int Ai = 0, Bi = 0; (Ai < An && A[Ai].fr > 0) || (Bi < Bn && B[Bi].fr > 0); ) {
    if (Bi == Bn || B[Bi].fr < 1 || (Ai < An && A[Ai].fr > 0 && A[Ai].fr > B[Bi].fr)) push(C, nl, A[Ai++]);
    else push(C, nl, B[Bi++]);
  }
  if(nl != An+Bn) C[nl] = make_pair(0, 0);
}
inline ll Qry(pair<int, ll> *A, int nl, int &p, int k) {
  for (; p+1 < nl && A[p+1].fr > 0 && F(A[p], k) > F(A[p+1], k); ++p);
  return F(A[p], k);
}
inline void cdq1(int l, int r, int d) {
  if (l == r) return Build(d, l);
  int mid = lower_bound(pre+l+1, pre+r, (pre[l]+pre[r+1]) >> 1) - pre - 1;
  cdq1(l, mid, d+1);
  cdq1(mid+1, r, d+1);
  Merge(cl[d+1] + pre[l], pre[mid+1] - pre[l], cl[d+1] + pre[mid+1], pre[r+1] - pre[mid+1], cl[d] + pre[l]);
  Merge(cm[d+1] + pre[l], pre[mid+1] - pre[l], cm[d+1] + pre[mid+1], pre[r+1] - pre[mid+1], cm[d] + pre[l]);
  Merge(cr[d+1] + pre[l], pre[mid+1] - pre[l], cr[d+1] + pre[mid+1], pre[r+1] - pre[mid+1], cr[d] + pre[l]);
}
inline void cdq2(int l, int r, int d, vector<int> &Q) {
  vector<int> nQ;
  int cli = 0, cmi = 0, cri = 0;
  for (auto i : Q) {
    if (r < ql[i]) mnto(ans[i], Qry(cl[d] + pre[l], pre[r+1] - pre[l], cli, qk[i]) + 2*nd[ql[i]] + cd[i]);
    else if (qr[i] < l) mnto(ans[i], Qry(cr[d] + pre[l], pre[r+1] - pre[l], cri, qk[i]) - 2*nd[qr[i]] + cd[i]);
    else if (ql[i] <= l && r <= qr[i]) mnto(ans[i], Qry(cm[d] + pre[l], pre[r+1] - pre[l], cmi, qk[i]) + cd[i]);
    else nQ.pb(i);
  }
  if (nQ.size()) {
    int mid = lower_bound(pre+l+1, pre+r, (pre[l]+pre[r+1]) >> 1) - pre - 1;
    cdq2(l, mid, d+1, nQ);
    cdq2(mid+1, r, d+1, nQ);
  }
}
inline void solve(int x) {
  cnt = 0;
  for (auto &[id, u, v] : B[x]) {
    if (v < 0) {
      cd[id] = ~v;
      v = u;
    } else cd[id] = 0;
    ql[id] = dfn[u] - dfn[x];
    qr[id] = dfn[v] - dfn[x];
  }
  for (int p = x; p; p = son[p]) {
    lsz[cnt] = sz[p] - sz[son[p]];
    pre[cnt+1] = pre[cnt] + lsz[cnt];
    nd[cnt++] = d[p];
  }
  for (auto [id, u, v] : B[x]) if (cd[id]) cd[id] = 2 * (d[cd[id]]-nd[ql[id]]);
  for (auto [u, p] : A[x]) rk[pre[dfn[p] - dfn[x]]++] = u;
  for (int i = 0; i < cnt; ++i) pre[i] -= lsz[i];
  vector<int> nw;
  for (auto [id, u, v] : B[x]) nw.pb(id);
  cdq1(0, cnt-1, 0);
  cdq2(0, cnt-1, 0, nw);
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  ll m;
  cin >> n >> m >> q;
  for (int i = 1; i <= n; ++i) cin >> a[i];
  for (int i = 1; i < n; ++i) {
    int u, v;
    ll w;
    cin >> u >> v >> w;
    add(u, v, w);
  }
  for (int i = 1; i <= q; ++i) {
    ll u, v;
    cin >> u >> v;
    u--; v--;
    qu[i] = u % n + 1;
    qv[i] = v % n + 1;
    qk[i] = abs(u/n - v/n);
  }
  dfs1(1, 0);
  dfs2(1, 1);
  iota(id+1, id+n+1, 1);
  sort(id+1, id+n+1, [&](const int &x, const int &y) {
    return a[x] > a[y];
  });
  for (int i = 1; i <= n; ++i) for (int j = id[i]; j; j = f[top[j]]) A[top[j]].pb({id[i], j});
  iota(id+1, id+q+1, 1);
  sort(id+1, id+q+1, [&](const int &x, const int &y) {
    return qk[x] < qk[y];
  });
  for (int i = 1; i <= q; ++i) insq(id[i]);
  fill(ans+1, ans+q+1, INF);
  for (int i = 1; i <= n; ++i) if (top[i] == i && B[i].size()) solve(i);
  for (int i = 1; i <= q; ++i) cout << ans[i] + bns[i] << '\n';
}