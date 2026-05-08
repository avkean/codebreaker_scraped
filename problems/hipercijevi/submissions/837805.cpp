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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, K, M;
  cin >> N >> K >> M;
  vector<vector<int>> adj(N+M+1);
  for (int i = 1; i <= M; ++i) {
    int tubeNode = N+i;
    for (int j = 0; j < K; ++j) {
      int station;
      cin >> station;
      adj[station].pb(tubeNode);
      adj[tubeNode].pb(station);
    }
  }
  vector<int> dist(N+M+1, -1);
  queue<int> q;
  dist[1] = 1;
  q.push(1);
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : adj[u]) {
      if (dist[v] != -1) continue;
      dist[v] = dist[u] + (v > N ? 0 : 1);
      q.push(v);
    }
  }
  cout << dist[N];
}