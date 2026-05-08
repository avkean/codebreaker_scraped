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

static const int MOD = 1e9+7;

ll modpow(ll a, ll e = MOD-2) {
  ll r = 1;
  while (e) {
    if (e & 1) r = r * a % MOD;
    a = a * a % MOD;
    e >>= 1;
  }
  return r;
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, k;
  cin >> n >> k;
  vector<pair<int, int>> black(k);
  for (int i = 0; i < k; ++i) {
    cin >> black[i].fr >> black[i].sc;
    black[i].fr--; black[i].sc--;
  }
  vector<ll> fact(n+1, 1), invf(n+1, 1);
  for (int i = 1; i <= n; ++i) fact[i] = fact[i-1] * i % MOD;
  invf[n] = modpow(fact[n]);
  for (int i = n; i > 0; --i) invf[i-1] = invf[i] * i % MOD;
  auto C = [&](int a, int b) -> ll {
    if (b < 0 || b > a) return 0;
    return fact[a] * invf[b] % MOD * invf[a-b] % MOD;
  };
  ll U = 0, U_nm = 0, U_na = 0, U_nb = 0;
  vector<bool> rowused(n), colused(n);
  for (int mask = 0; mask < (1<<k); ++mask) {
    fill(rowused.begin(), rowused.end(), 0);
    fill(colused.begin(), colused.end(), 0);
    bool valid = 1, hasmain = 0, hasanti = 0;
    int chosen = 0;
    for (int i = 0; i < k; ++i) if (mask & (1<<i)) {
      int r = black[i].fr, c = black[i].sc;
      if (rowused[r] || colused[c]) {
        valid = 0;
        break;
      }
      rowused[r] = colused[c] = 1;
      chosen++;
      if (r == c) hasmain = 1;
      if (r+c == n-1) hasanti = 1;
    }
    if (!valid) continue;
    int free = n-chosen;
    ll sign = (chosen & 1 ? MOD-1 : 1);
    U = (U + sign * fact[free]) % MOD;
    ll cntmain = 0;
    if (!hasmain) {
      int m = 0;
      for (int i = 0; i < n; ++i) if (!rowused[i] && !colused[i]) m++;
      for (int j = 0; j <= m; ++j) {
        ll term = C(m, j) * fact[free-j] % MOD;
        cntmain = (cntmain + (j & 1 ? MOD-term : term)) % MOD;
      }
    }
    U_nm = (U_nm + sign * cntmain) % MOD;
    ll cntanti = 0;
    if (!hasanti) {
      int u = 0;
      for (int i = 0; i < n; ++i) if (!rowused[i] && !colused[n-1-i]) u++;
      for (int j = 0; j <= u; ++j) {
        ll term = C(u, j) * fact[free-j] % MOD;
        cntanti = (cntanti + (j & 1 ? MOD-term : term)) % MOD;
      }
    }
    U_na = (U_na + sign * cntanti) % MOD;
    ll cntboth = 0;
    if (!hasmain && !hasanti) {
      struct Cell { int r, c; };
      vector<Cell> F;
      for (int i = 0; i < n; ++i) if (!rowused[i] && !colused[i]) F.pb({i, i});
      for (int i = 0; i < n; ++i) if (i != n-1-i && !rowused[i] && !colused[n-1-i]) F.pb({i, n-1-i});
      int m = F.size();
      vector<vector<int>> adj(m);
      for (int i = 0; i < m; ++i) for (int j = i+1; j < m; ++j) if (F[i].r == F[j].r || F[i].c == F[j].c) {
        adj[i].pb(j);
        adj[j].pb(i);
      }
      vector<bool> seen(m, 0);
      vector<ll> Rdiag(1, 1);
      for (int s = 0; s < m; ++s) {
        if (seen[s]) continue;
        vector<int> comp;
        queue<int> q;
        q.push(s);
        seen[s] = 1;
        while (!q.empty()) {
          int u = q.front();
          q.pop();
          comp.pb(u);
          for (int v : adj[u]) if (!seen[v]) {
            seen[v] = 1;
            q.push(v);
          }
        }
        int sz = comp.size();
        vector<ll> Rcomp(sz+1, 0);
        for (int mask2 = 0; mask2 < (1<<sz); ++mask2) {
          vector<int> rr, cc;
          bool ok = 1;
          for (int b = 0; b < sz; ++b) if (mask2 & (1<<b)) {
            rr.pb(F[comp[b]].r);
            cc.pb(F[comp[b]].c);
          }
          for (int x = 0; x < rr.size() && ok; ++x) for (int y = x+1; y < rr.size(); ++y) if (rr[x] == rr[y] || cc[x] == cc[y]) ok = 0;
          if (ok) Rcomp[__builtin_popcount(mask2)]++;
        }
        vector<ll> newR(Rdiag.size()+sz);
        for (int a = 0; a < Rdiag.size(); ++a) for (int b = 0; b <= sz; ++b) newR[a+b] = (newR[a+b] + Rdiag[a] * Rcomp[b]) % MOD;
        Rdiag.swap(newR);
      }
      for (int j = 0; j < Rdiag.size() && j <= free; ++j) {
        ll term = Rdiag[j] * fact[free-j] % MOD;
        cntboth = (cntboth + (j & 1 ? MOD-term : term)) % MOD;
      }
    }
    U_nb = (U_nb + sign * cntboth) % MOD;
  }
  ll ans = (U - U_nm - U_na + U_nb) % MOD;
  if (ans < 0) ans += MOD;
  cout << ans;
}