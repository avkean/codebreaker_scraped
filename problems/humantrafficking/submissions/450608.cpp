#include <bits/stdc++.h>
using namespace std;

const int N = 3e5 + 10;
const int M = 1e6 + 10;
const long long INF = 1e18;

int n, m;
array<int, 4> edges[M];
vector<int> adj[N];
long long d[N], a[N], b[N];


int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  cin >> n >> m;
  for (int i = 1; i <= m; ++i) {
    int u, v, w, r;
    cin >> u >> v >> w >> r;
    edges[i] = {u, v, w, r};
    //adj[u].push_back(i);
    adj[v].push_back(i);
  }

  for (int i = 1; i <= n; ++i) {
    d[i] = a[i] = b[i] = INF;
  }
  priority_queue<array<long long, 2>> pq;
  d[n] = a[n] = b[n] = 0;
  pq.push({0, n});

  while (!pq.empty()) {
    auto [dist, u] = pq.top();
    pq.pop();
    dist *= -1;
    if (dist != d[u]) {
      continue;
    }
    for (int id: adj[u]) {
      auto [x, y, w, r] = edges[id];
      int v = x ^ y ^ u;
      //cerr << "--> " << v << ' ' << w << ' ' << r << endl;

      if (r == 0) {
        a[v] = min(a[v], d[u] + w);
      }
      if (r == 1) {
        b[v] = min(b[v], d[u] + w);
      }

      long long val = a[v] - (b[v] < a[v]);
      if (d[v] > val) {
        d[v] = val;
        pq.push({-d[v], v});
      }

    }
  }

  cout << d[1] << '\n';

  return 0;
}


