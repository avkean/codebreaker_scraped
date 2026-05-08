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

const ll INF = 4e18;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, T;
  cin >> N >> T;
  vector<int> S(N+1);
  vector<ll> C(N+1);
  for (int i = 1; i <= N; ++i) cin >> S[i] >> C[i];
  int SHIFT = T, MAXV = T<<1|1;
  vector<int> dist(MAXV, T+1);
  vector<int> parent(MAXV, -1);
  vector<int> used(MAXV, -1);
  vector<vector<int>> bucket(T+1);
  dist[SHIFT] = 0;
  bucket[0].pb(SHIFT);
  int ptr = 0;
  while (ptr <= T) {
    if (bucket[ptr].empty()) {
      ptr++;
      continue;
    }
    int u = bucket[ptr].back();
    bucket[ptr].ppb();
    if (dist[u] != ptr) continue;
    int real_u = u - SHIFT;
    for (int i = 1; i <= N; ++i) {
      int v_real = real_u + S[i];
      if (v_real < -T || v_real > T) continue;
      int v = v_real + SHIFT;
      int nd = dist[u] + C[i];
      if (nd <= T && nd < dist[v]) {
        dist[v] = nd;
        parent[v] = u;
        used[v] = i;
        bucket[nd].pb(v);
      }
    }
  }
  int target = T + SHIFT;
  vector<int> ans;
  int cur = target;
  while (cur != SHIFT) {
    ans.pb(used[cur]);
    cur = parent[cur];
  }
  reverse(ans.begin(), ans.end());
  cout << ans.size() << '\n';
  for (int x : ans) cout << x << ' ';
}