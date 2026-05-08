#include <bits/stdc++.h>
using namespace std;

const int N = 3e5 + 10;
const long long INF = 1e18;

int n, m, w;
int s, b[3];
long long dist[N], tmp[N];
vector<array<int, 2>> adj[N];

void dijkstra(long long d[N]) {
  priority_queue<array<long long, 2>, vector<array<long long, 2>>, greater<array<long long, 2>>> pq;
  for (int i = 1; i <= n; ++i) {
    pq.push({d[i], i});
  }
  while (!pq.empty()) {
    auto [du, u] = pq.top();
    pq.pop();
    if (du != d[u]) {
      continue;
    }
    for (auto [v, w] : adj[u]) {
      if (d[v] > d[u] + w) {
        d[v] = d[u] + w;
        pq.push({d[v], v});
      }
    }
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  cin >> n >> m;
  cin >> w;
  cin >> s >> b[0] >> b[1] >> b[2];
  for (int i = 1; i <= m; ++i) {
    int u, v, w;
    cin >> u >> v >> w;
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
  }

  long long ans = INF;
  
  sort(b, b + 3);
  do {
    fill(dist, dist + N, INF);
    dist[s] = 0;
    dijkstra(dist);
    for (int i = 0; i < 3; ++i) {
      fill(tmp, tmp + N, INF);
      tmp[b[i]] = 0;
      dijkstra(tmp);
      for (int j = 1; j <= n; ++j) {
        dist[j] = max(dist[j], tmp[j] * w);
      }
      dijkstra(dist);
    }
    ans = min(ans, dist[1]);
  } while (next_permutation(b, b + 3));

  cout << ans;
}