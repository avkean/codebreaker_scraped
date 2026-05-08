#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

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

//inputs
int N, S, Q, E;
struct Edge { int to, idx; ll w; };
vector<vector<Edge>> adj;
vector<int> A, B;
vector<ll> W;

//tools
vector<int> parent_, depth_;
vector<ll> distroot;
vector<int> tin, tout;
int timer_dfs = 0;

void dfs_root(int root = 1) {
  parent_.assign(N+1, -1);
  depth_.assign(N+1, 0);
  distroot.assign(N+1, 0);
  tin.assign(N+1, 0);
  tout.assign(N+1, 0);
  timer_dfs = 0;
  // (node, parent, state, iterator idx)
  vector<tuple<int, int, int, int>> st;
  st.emplace_back(root, -1, 0, 0);
  while (!st.empty()) {
    auto [u, p, state, it] = st.back();
    st.ppb();
    if (state == 0) {
      parent_[u] = p;
      tin[u] = ++timer_dfs;
      st.emplace_back(u, p, 1, 0);
      for (auto &e : adj[u]) {
        int v = e.to;
        if (v == p) continue;
        depth_[v] = depth_[u]+1;
        distroot[v] = distroot[u] + e.w;
        st.emplace_back(v, u, 0, 0);
      }
    } else tout[u] = timer_dfs;
  }
}

//centroid decomposition
vector<int> subsize, tmp_nodes;
vector<char> dead;

int compute_size(int u, int p) {
  subsize[u] = 1;
  tmp_nodes.pb(u);
  for (auto &e : adj[u]) {
    int v = e.to;
    if (v == p || dead[v]) continue;
    subsize[u] += compute_size(v, u);
  }
  return subsize[u];
}

int find_centroid(int u, int p, int tot) {
  for (auto &e : adj[u]) {
    int v = e.to;
    if (v == p || dead[v]) continue;
    if (subsize[v] > tot/2) return find_centroid(v, u, tot);
  }
  return u;
}

struct Centroid {
  vector<int> tins;
  vector<ll> seg;
  int n;
  void build_from_vals(const vector<pair<int, ll>>& arr) {
    n = (int)arr.size();
    tins.resize(n);
    vector<ll> base(n);
    for (int i = 0; i < n; ++i) {
      tins[i] = arr[i].fr;
      base[i] = arr[i].sc;
    }
    int sz = 1;
    while (sz < n) sz <<= 1;
    seg.assign(sz<<1, INF);
    for (int i = 0; i < n; ++i) seg[sz+i] = base[i];
    for (int i = sz-1; i > 0; --i) seg[i] = min(seg[i<<1], seg[i<<1|1]);
  }
  ll query(int l, int r) {
    if (l > r) return INF;
    int sz = (int)seg.size()/2;
    int L = l+sz, R = r+sz;
    ll ans = INF;
    while (L <= R) {
      if (L & 1) mnto(ans, seg[L++]);
      if (!(R & 1)) mnto(ans, seg[R--]);
      L >>= 1;
      R >>= 1;
    }
    return ans;
  }
};

vector<Centroid> centroids;
vector<vector<pair<int, ll>>> centroidslist;

void collect_node_dist(int u, int p, ll dist, vector<pair<int, ll>>& nodes) {
  nodes.emplace_back(u, dist);
  for (auto &e : adj[u]) {
    int v = e.to;
    if (v == p || dead[v]) continue;
    collect_node_dist(v, u, dist + e.w, nodes);
  }
}

void build_centroid(int entry, int cid) {
  tmp_nodes.clear();
  int tot = compute_size(entry, -1);
  int c = find_centroid(entry, -1, tot);
  vector<pair<int, ll>> nodes;
  nodes.reserve(tmp_nodes.size());
  collect_node_dist(c, -1, 0, nodes);
  for (auto &pr : nodes) {
    int node = pr.fr;
    ll d = pr.sc;
    centroidslist[node].pb({cid, d});
  }
  vector<pair<int, ll>> arr;
  arr.reserve(nodes.size());
  extern vector<char> isshop;
  for (auto &pr : nodes) {
    int node = pr.fr;
    ll d = pr.sc;
    if (isshop[node]) arr.emplace_back(tin[node], d);
    else arr.emplace_back(tin[node], INF);
  }
  sort(arr.begin(), arr.end(), [](const pair<int, ll>& a, const pair<int, ll>& b) {
    return a.fr < b.fr;
  });
  centroids[cid].build_from_vals(arr);
  dead[c] = 1;
  for (auto &e : adj[c]) {
    int v = e.to;
    if (dead[v]) continue;
    build_centroid(v, cid+1);
  }
}

int nextcentroidid = 0;

void decompose(int entry) {
  tmp_nodes.clear();
  int tot = compute_size(entry, -1);
  int c = find_centroid(entry, -1, tot);
  int cid = nextcentroidid++;
  vector<pair<int, ll>> nodes;
  nodes.reserve(tmp_nodes.size());
  collect_node_dist(c, -1, 0, nodes);
  for (auto &pr : nodes) {
    int node = pr.fr;
    ll d = pr.sc;
    centroidslist[node].pb({cid, d});
  }
  extern vector<char> isshop;
  vector<pair<int, ll>> arr;
  arr.reserve(nodes.size());
  for (auto &pr : nodes) {
    int node = pr.fr;
    ll d = pr.sc;
    if (isshop[node]) arr.emplace_back(tin[node], d);
    else arr.emplace_back(tin[node], INF);
  }
  sort(arr.begin(), arr.end(), [](const pair<int, ll>& a, const pair<int, ll> &b) {
    return a.fr < b.fr;
  });
  centroids.emplace_back();
  centroids.back().build_from_vals(arr);
  dead[c] = 1;
  for (auto &e : adj[c]) {
    int v = e.to;
    if (dead[v]) continue;
    decompose(v);
  }
}

vector<char> isshop;

ll query_range_min(int node, int L, int R) {
  ll ans = INF;
  for (auto &p : centroidslist[node]) {
    int cid = p.fr;
    ll dnode_cent = p.sc;
    auto &ct = centroids[cid];
    auto itL = lower_bound(ct.tins.begin(), ct.tins.end(), L);
    auto itR = upper_bound(ct.tins.begin(), ct.tins.end(), R);
    if (itL == ct.tins.end()) continue;
    int lidx = itL - ct.tins.begin();
    int ridx = itR - ct.tins.begin() - 1;
    if (lidx <= ridx) {
      ll best = ct.query(lidx, ridx);
      if (best < INF) mnto(ans, dnode_cent + best);
    }
  }
  return ans;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> S >> Q >> E;
  adj.assign(N+1, {});
  A.assign(N, 0);
  B.assign(N, 0);
  W.assign(N, 0);
  for (int i = 1; i < N; ++i) {
    int a, b;
    ll w;
    cin >> a >> b >> w;
    A[i] = a; B[i] = b; W[i] = w;
    adj[a].pb({b, i, w});
    adj[b].pb({a, i, w});
  }
  isshop.assign(N+1, 0);
  for (int i = 0; i < S; ++i) {
    int c;
    cin >> c;
    isshop[c] = 1;
  }
  dfs_root(E);
  vector<int> edgechild(N, -1);
  for (int i = 1; i < N; ++i) {
    int a = A[i], b = B[i];
    if (parent_[a] == b) edgechild[i] = a;
    else if (parent_[b] == a) edgechild[i] = b;
    else {
      if (depth_[a] > depth_[b]) edgechild[i] = a;
      else edgechild[i] = b;
    }
  }
  subsize.assign(N+1, 0);
  dead.assign(N+1, 0);
  centroids.clear();
  centroidslist.assign(N+1, {});
  nextcentroidid = 0;
  decompose(E);
  while (Q--) {
    int I, R;
    cin >> I >> R;
    int child = edgechild[I];
    int L = tin[child], Rint = tout[child];
    int tR = tin[R];
    if (!(L <= tR && tR <= Rint)) {
      cout << "escaped\n";
      continue;
    }
    ll ans = query_range_min(R, L, Rint);
    if (ans >= INF/2) cout << "oo\n";
    else cout << ans << '\n';
  }
}