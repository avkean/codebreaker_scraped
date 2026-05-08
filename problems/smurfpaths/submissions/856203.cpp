#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAXN = 5e5;
const ll INF = 1e18;

vector <ll> adj[MAXN+5];

ll t, tin[MAXN+5], tout[MAXN+5];

void dfs(ll idx, ll par) {
      tin[idx] = ++t;
      for (auto i : adj[idx]) {
            if (i != par) dfs(i, idx);
      }
      tout[idx] = t;
}

struct BIT {
      ll N;
      vector <ll> bit;
      BIT (ll _n) {
            N = _n;
            bit.resize(N + 5);
      }

      void update(ll idx, ll val) {
            for (; idx <= N; idx += idx & -idx) bit[idx] += val;
      }

      ll get(ll idx) {
            ll ans = 0;
            for (; idx >= 1; idx -= idx & -idx) ans += bit[idx];
            return ans;
      }
      
      ll query(ll l, ll r) {
            return get(r) - get(l - 1);
      }
};

struct ST {
      ll l, r;
      ST *lf, *rg;
      pair<ll, ll> val;
      ll lz = 0;

      void build() {
            if (l == r) {
                  val = {0, l};
                  return;
            }
            ll mid = (l + r) / 2;
            lf = new ST(), rg = new ST();
            lf->l = l, lf->r = mid, rg->l = mid+1, rg->r = r;
            lf->build(), rg->build();
            val = max(lf->val, rg->val);
      }

      void push() {
            lf->val.first += lz;
            rg->val.first += lz;
            lf->lz += lz;
            rg->lz += lz;
            lz = 0;
      }

      void update(ll x, ll y, ll cur) {
            if (l > y || r < x) return;
            if (l >= x && r <= y) {
                  val.first += cur;
                  lz += cur;
            }
            else {
                  push();
                  lf->update(x, y, cur), rg->update(x, y, cur);
                  val = max(lf->val, rg->val);
            }
      }

      pair<ll, ll> query(ll x, ll y) {
            if (l > y || r < x) return {-INF, -INF};
            if (l >= x && r <= y) return val;
            push();
            return max(lf->query(x, y), rg->query(x, y));
      }
} sg;

int main() {
      ios_base::sync_with_stdio(0); cin.tie(0);

      ll N, X; cin >> N >> X;

      vector <ll> A(N+5);
      sg.l = 1, sg.r = N;
      sg.build();

      for (int i = 1; i <= N; i++) {
            cin >> A[i];
      }

      for (int i = 2; i <= N; i++) {
            ll x, y; cin >> x >> y;
            adj[x].push_back(y), adj[y].push_back(x);
      }

      dfs(1, -1);

      BIT bit(N);

      ll res = 0;
      for (int i = 1; i <= N; i++) {
            if (A[i] >= X) {
                  bit.update(tin[i], 1);
                  sg.update(tin[i], tin[i], -INF);
                  res++;
            }
            else {
                  sg.update(tin[i], tin[i], A[i]);
            }
      }

      ll Q; cin >> Q;
      for (int i = 1; i <= Q; i++) {
            ll t; cin >> t;
            if (t == 1) {
                  ll idx, d; cin >> idx >> d;
                  sg.update(tin[idx], tout[idx], d);
                  while (sg.query(1, N).first >= X) {
                        ll now = sg.query(1, N).second;
                        bit.update(now, 1);
                        sg.update(now, now, -INF);
                        res++;
                  }
            }
            else {
                  ll idx; cin >> idx;
                  cout << bit.query(tin[idx], tout[idx]) * (res - bit.query(tin[idx], tout[idx])) << "\n";
            }
      }
}

/*

*/