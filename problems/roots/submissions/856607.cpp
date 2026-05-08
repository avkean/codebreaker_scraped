#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAXN = 2e5;

ll dp[MAXN+5], A[MAXN+5];

vector <ll> adj[MAXN+5], isi[MAXN+5];

ll tin[MAXN+5], tout[MAXN+5], t;

ll ans = 0;

void reroot(ll idx, ll par) {
      ll cnt = 0;
      ans += (!dp[idx]);
      for (auto i : adj[idx]) {
            if (i != par) {
                  cnt += dp[i];
            }
      }
      if (cnt >= 2) return;
      for (auto i : adj[idx]) {
            if (i != par) {
                  if (!cnt || (cnt && dp[i])) {
                        ll now = upper_bound(isi[A[i]].begin(), isi[A[i]].end(), tout[i]) - lower_bound(isi[A[i]].begin(), isi[A[i]].end(), tin[i]);
                        now = isi[A[i]].size() - now;
                        ll now2 = upper_bound(isi[A[idx]].begin(), isi[A[idx]].end(), tout[i]) - lower_bound(isi[A[idx]].begin(), isi[A[idx]].end(), tin[i]);
                        now2 = isi[A[idx]].size() - now2 - 1;
                        
                        if (!now && !now2) reroot(i, idx);
                  }
            }
      }
}

void dfs(ll idx, ll par) {
      dp[idx] = bool(upper_bound(isi[A[idx]].begin(), isi[A[idx]].end(), tout[idx]) - upper_bound(isi[A[idx]].begin(), isi[A[idx]].end(), tin[idx]));
      for (auto i : adj[idx]) {
            if (i != par) {
                  dfs(i, idx);
                  dp[idx] |= dp[i];
            }
      }
}

void init(ll idx, ll par) {
      tin[idx] = ++t;
      isi[A[idx]].push_back(tin[idx]);
      for (auto i : adj[idx]) {
            if (i != par) {
                  init(i, idx);
            }
      }
      tout[idx] = t;
}

int main() {
      ios_base::sync_with_stdio(0); cin.tie(0);

      ll N; cin >> N;
      vector <ll> comp;
      for (int i = 1; i <= N; i++) {
            cin >> A[i];
            comp.push_back(A[i]);
      }
      for (int i = 2; i <= N; i++) {
            ll u, v; cin >> u >> v;
            adj[u].push_back(v), adj[v].push_back(u);
      }

      sort(comp.begin(), comp.end());
      comp.erase(unique(comp.begin(), comp.end()), comp.end());
      
      for (int i = 1; i <= N; i++) {
            A[i] = lower_bound(comp.begin(), comp.end(), A[i]) - comp.begin() + 1;
      }

      init(1, -1);
      dfs(1, -1);
      reroot(1, -1);

      cout << ans << "\n";
}

/*

*/