#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAX = 2e5;

struct QI {
  int qi, pos;
  ll delta;
};

struct L {
  ll m, c;
  ll eval(ll x) const { return m*x+c; }
};

struct Node {
  L line;
  int left, right;
};

Node tree[MAX];
int node_cnt = 0, root = 0;

int new_node() {
  int id = ++node_cnt;
  tree[id].line = {0, -1};
  tree[id].left = tree[id].right = 0;
  return id;
}

void insert(int &id, int l, int r, L nw, const vector<ll> &D) {
  if (!id) id = new_node();
  if (tree[id].line.c == -1) {
    tree[id].line = nw;
    return;
  }
  int mid = l+(r-l)/2;
  bool lb = nw.eval(D[l]) > tree[id].line.eval(D[l]);
  bool mb = nw.eval(D[mid]) > tree[id].line.eval(D[mid]);
  if (mb) swap(tree[id].line, nw);
  if (l == r) return;
  if (lb != mb) insert(tree[id].left, l, mid, nw, D);
  else insert(tree[id].right, mid+1, r, nw, D);
}

ll query(int id, int l, int r, int idx, const vector<ll> &D) {
  if (!id) return 0;
  ll res = tree[id].line.c != -1 ? tree[id].line.eval(D[idx]) : 0;
  if (l == r) return res;
  int mid = l+(r-l)/2;
  if (idx <= mid) res = max(res, query(tree[id].left, l, mid, idx, D));
  else res = max(res, query(tree[id].right, mid+1, r, idx, D));
  return res;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int N, Q;
  cin >> N >> Q;
  vector<ll> T(N), A(N), B(N), C(N), Uv, Vv;
  for (int i = 0; i < N; ++i) {
    cin >> T[i] >> A[i] >> B[i] >> C[i];
    if (A[i] < B[i]) {
      Uv.push_back(T[i]-A[i]);
      Vv.push_back(T[i]+A[i]);
      Vv.push_back(T[i]+2*B[i]-A[i]);
    } else {
      Vv.push_back(T[i]+A[i]);
      Uv.push_back(T[i]-A[i]);
      Uv.push_back(T[i]+A[i]-2*B[i]);
    }
  }
  sort(Uv.begin(), Uv.end());
  Uv.erase(unique(Uv.begin(), Uv.end()), Uv.end());
  sort(Vv.begin(), Vv.end());
  Vv.erase(unique(Vv.begin(), Vv.end()), Vv.end());
  int K = Uv.size(), M = Vv.size();
  vector<ll> U(K+2, 0), V(M+2, 0);
  for (int i = 0; i < K; ++i) U[i+1] = Uv[i];
  for (int i = 0; i < M; ++i) V[i+1] = Vv[i];
  vector<vector<int>> costh(K+2, vector<int>(M+2, 0)), costv(K+2, vector<int>(M+2, 0));
  for (int i = 0; i < N; ++i) {
    ll t = T[i], a = A[i], b = B[i], c = C[i]/2;
    if (a < b) {
      ll u = t-a;
      int x = lower_bound(U.begin()+1, U.begin()+K+1, u)-U.begin(), ys = lower_bound(V.begin()+1, V.begin()+M+1, t+a)-V.begin(), ye = lower_bound(V.begin()+1, V.begin()+M+1, t+2*b-a)-V.begin();
      for (int y = ys; y < ye; ++y) costv[x][y] = max(costv[x][y], (int)c);
    } else {
      ll v = t+a;
      int y = lower_bound(V.begin()+1, V.begin()+M+1, v)-V.begin(), xs = lower_bound(U.begin()+1, U.begin()+K+1, t-a)-U.begin(), xe = lower_bound(U.begin()+1, U.begin()+K+1, t+a-2*b)-U.begin();
      for (int x = xs; x < xe; ++x) costh[x][y] = max(costh[x][y], (int)c);
    }
  }
  vector<vector<QI>> qbr(M+2), qbc(K+2);
  vector<ll> ans(Q, 0);
  for (int q = 0; q < Q; ++q) {
    ll P, X;
    cin >> P >> X;
    ll u = P-X, v = P+X;
    int i = lower_bound(U.begin()+1, U.begin()+K+1, u)-U.begin();
    ll du = (i <= K) ? U[i]-u : 0;
    int j = lower_bound(V.begin()+1, V.begin()+M+1, v)-V.begin();
    ll dv = (j <= M) ? V[j]-v : 0;
    if (i <= K && j <= M) {
      qbr[j].push_back({q, i, dv});
      qbc[i].push_back({q, j, du});
    }
  }
  vector<ll> ndp(K+2, 0), cdp(K+2, 0);
  for (int j = M; j > 0; --j) {
    for (int i = K; i > 0; --i) {
      ll o1 = (i < K) ? cdp[i+1]+1ll*costh[i][j]*(U[i+1]-U[i]) : 0;
      ll o2 = (j < M) ? ndp[i]+1ll*costv[i][j]*(V[j+1]-V[j]) : 0;
      cdp[i] = max(o1, o2);
    }
    if (!qbr[j].empty()) {
      vector<ll> D;
      for (auto &q : qbr[j]) D.push_back(q.delta);
      sort(D.begin(), D.end());
      D.erase(unique(D.begin(), D.end()), D.end());
      node_cnt = root = 0;
      sort(qbr[j].begin(), qbr[j].end(), [](const QI &a, const QI &b) {
        return a.pos > b.pos;
      });
      int ptr = K;
      for (auto &q : qbr[j]) {
        while (ptr >= q.pos) {
          L nw = {costv[ptr][j-1], cdp[ptr]};
          insert(root, 0, D.size()-1, nw, D);
          ptr--;
        }
        int di = lower_bound(D.begin(), D.end(), q.delta)-D.begin();
        ans[q.qi] = max(ans[q.qi], query(root, 0, D.size()-1, di, D));
      }
    }
    ndp = cdp;
  }
  vector<ll> ndc(M+2, 0), cdc(M+2, 0);
  for (int i = K; i > 0; --i) {
    for (int j = M; j > 0; --j) {
      ll o1 = (i < K) ? ndc[j]+1ll*costh[i][j]*(U[i+1]-U[i]) : 0;
      ll o2 = (j < M) ? cdc[j+1]+1ll*costv[i][j]*(V[j+1]-V[j]) : 0;
      cdc[j] = max(o1, o2);
    }
    if (!qbc[i].empty()) {
      vector<ll> D;
      for (auto &q : qbc[i]) D.push_back(q.delta);
      sort(D.begin(), D.end());
      D.erase(unique(D.begin(), D.end()), D.end());
      node_cnt = root = 0;
      sort(qbc[i].begin(), qbc[i].end(), [](const QI &a, const QI &b) {
        return a.pos > b.pos;
      });
      int ptr = M;
      for (auto &q : qbc[i]) {
        while (ptr >= q.pos) {
          L nw = {costh[i-1][ptr], cdc[ptr]};
          insert(root, 0, D.size()-1, nw, D);
          ptr--;
        }
        int di = lower_bound(D.begin(), D.end(), q.delta)-D.begin();
        ans[q.qi] = max(ans[q.qi], query(root, 0, D.size()-1, di, D));
      }
    }
    ndc = cdc;
  }
  for (int i = 0; i < Q; ++i) cout << ans[i] << '\n';
}