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

const ll INF = (ll)9e18;

struct Line {
  ll m, b;
  Line(ll _m = 0, ll _b = INF): m(_m), b(_b) {}
  ll eval(ll x) const { return m * x + b; }
};

struct LiChao {
  struct Node {
    Line ln;
    int l = -1, r = -1;
    Node(): ln(Line()), l(-1), r(-1) {}
  };
  vector<Node> pool;
  int root = -1;
  int Xmin, Xmax;
  LiChao() {}
  LiChao(int xmin, int xmax): Xmin(xmin), Xmax(xmax) { pool.reserve(16); }
  int new_node(const Line &ln) {
    pool.pb({});
    pool.back().ln = ln;
    pool.back().l = pool.back().r = -1;
    return pool.size()-1;
  }
  int insert_line(int idx, int l, int r, Line nw) {
    if (idx == -1) {
      int id = new_node(nw);
      return id;
    }
    Line cur = pool[idx].ln;
    int mid = (l + r) >> 1;
    if (nw.eval(mid) < cur.eval(mid)) {
      pool[idx].ln = nw;
      nw = cur;
    }
    if (l == r) return idx;
    if (nw.eval(l) < pool[idx].ln.eval(l)) pool[idx].l = insert_line(pool[idx].l, l, mid, nw);
    else if (nw.eval(r) < pool[idx].ln.eval(r)) pool[idx].r = insert_line(pool[idx].r, mid+1, r, nw);
    return idx;
  }
  void add_line(const Line &ln) {
    root = insert_line(root, Xmin, Xmax, ln);
  }
  ll query_node(int idx, int l, int r, int x) const {
    if (idx == -1) return INF;
    ll res = pool[idx].ln.eval(x);
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) {
      ll sub = query_node(pool[idx].l, l, mid, x);
      return min(res, sub);
    } else {
      ll sub = query_node(pool[idx].r, mid+1, r, x);
      return min(res, sub);
    }
  }
  ll query(int x) const {
    if (root == -1) return INF;
    return query_node(root, Xmin, Xmax, x);
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Y;
  cin >> N >> Y;
  int total = N + Y;
  vector<int> P(total+1);
  vector<ll> T(total+1);
  for (int i = 1; i <= total; ++i) cin >> P[i] >> T[i];
  vector<ll> M(total+1, 0);
  for (int i = 1; i <= Y; ++i) cin >> M[N + i];
  vector<vector<pair<int, ll>>> children(total+1);
  int root = 1;
  for (int i = 1; i <= total; ++i) {
    if (P[i] == -1) continue;
    children[P[i]].pb({i, T[i]});
  }
  vector<ll> depth(total+1, 0);
  {
    vector<int> st;
    st.pb(root);
    while (!st.empty()) {
      int u = st.back();
      st.ppb();
      for (auto &ch : children[u]) {
        int v = ch.fr;
        ll w = ch.sc;
        depth[v] = depth[u] + w;
        st.pb(v);
      }
    }
  }
  vector<int> stack, post;
  stack.pb(root);
  post.reserve(total);
  while (!stack.empty()) {
    int u = stack.back();
    stack.ppb();
    post.pb(u);
    for (auto &pr : children[u]) stack.pb(pr.fr);
  }
  reverse(post.begin(), post.end());
  vector<int> sz(total+1, 0);
  vector<ll> sumdist(total+1, 0), ans(total+1, 0);
  vector<vector<Line>*> linesPtr(total+1, 0);
  vector<LiChao*> chtPtr(total+1, 0);
  int Xmin = 1, Xmax = Y;
  for (int u : post) {
    if (u > N && children[u].empty()) {
      sz[u] = 1;
      sumdist[u] = 0;
      auto *vec = new vector<Line>();
      vec->reserve(1);
      vec->pb(Line(depth[u], M[u]));
      linesPtr[u] = vec;
      LiChao *lc = new LiChao(Xmin, Xmax);
      lc->pool.reserve(16);
      lc->add_line(vec->back());
      chtPtr[u] = lc;
    } else {
      sz[u] = 0;
      sumdist[u] = 0;
      int heavy = -1;
      size_t heavysize = 0;
      for (auto &pr : children[u]) {
        int v = pr.fr;
        ll w = pr.sc;
        sz[u] += sz[v];
        sumdist[u] += sumdist[v] + (ll)sz[v] * w;
        if (linesPtr[v] && linesPtr[v]->size() > heavysize) {
          heavysize = linesPtr[v]->size();
          heavy = v;
        }
      }
      if (heavy == -1) {
        linesPtr[u] = new vector<Line>();
        chtPtr[u] = new LiChao(Xmin, Xmax);
      } else {
        linesPtr[u] = linesPtr[heavy];
        chtPtr[u] = chtPtr[heavy];
        linesPtr[heavy] = 0;
        chtPtr[heavy] = 0;
        for (auto &pr : children[u]) {
          int v = pr.fr;
          if (v == heavy) continue;
          if (!linesPtr[v]) continue;
          for (auto &ln : *linesPtr[v]) {
            chtPtr[u]->add_line(ln);
            linesPtr[u]->pb(ln);
          }
          delete linesPtr[v];
          linesPtr[v] = 0;
          delete chtPtr[v];
          chtPtr[v] = 0;
        }
      }
    }
    if (u <= N) {
      ll k = sz[u], sumd = sumdist[u], best = INF;
      if (chtPtr[u]) best = chtPtr[u]->query(k);
      ans[u] = sumd + best - k * depth[u];
    }
  }
  for (int i = 1; i <= N; ++i) cout << ans[i] << ' ';
  for (int i = 1; i <= total; ++i) {
    if (linesPtr[i]) { delete linesPtr[i]; linesPtr[i] = 0; }
    if (chtPtr[i]) { delete chtPtr[i]; chtPtr[i] = 0; }
  }
}