#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 1e18;

struct O {
  int l, r;
  ll cost;
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int n, m, k;
  cin >> n >> m >> k;
  vector<int> a(m);
  for (int i = 0; i < m; ++i) cin >> a[i];
  vector<ll> c(m);
  for (int i = 0; i < m; ++i) cin >> c[i];
  string x_str;
  cin >> x_str;
  vector<int> x(m);
  for (int i = 0; i < m; ++i) x[i] = x_str[i]-'0';
  int num_states = 1;
  for (int i = 0; i < m; ++i) num_states*=k;
  vector<O> ops;
  for (int l = 0; l < m; ++l) for (int r = l; r < m; ++r) ops.push_back({l, r, c[l]+c[r]});
  vector<ll> dist(num_states, INF);
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
  dist[0] = 0;
  pq.push({0, 0});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d > dist[u]) continue;
    int u_arr[5], temp = u;
    for (int i = m-1; i >= 0; --i) {
      u_arr[i] = temp%k;
      temp /= k;
    }
    for (const auto &op : ops) {
      int v_arr[5];
      for (int i = 0; i < m; ++i) v_arr[i] = u_arr[i];
      for (int i = op.l; i <= op.r; ++i) v_arr[i] = (v_arr[i]+a[i])%k;
      int v = 0;
      for (int i = 0; i < m; ++i) v = v*k+v_arr[i];
      if (dist[u]+op.cost < dist[v]) {
        dist[v] = dist[u]+op.cost;
        pq.push({dist[v], v});
      }
    }
  }
  for (int i = 0; i < n; ++i) {
    string v_str;
    cin >> v_str;
    int ts = 0;
    for (int j = 0; j < m; ++j) ts = ts*k+((x[j]-(v_str[j]-'0')+k)%k);
    if (dist[ts] == INF) cout << -1 << '\n';
    else cout << dist[ts] << '\n';
  }
}