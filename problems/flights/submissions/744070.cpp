#include <bits/stdc++.h>

using namespace std;

#define int long long

#define rep0(i,e) for(int i=0;i<e;i++)

#define rep(i,s,e) for(int i=s;i<=e;i++)

#define vi vector<int>

#define pii pair<int,int>

#define tup pair<int, pii>

#define fi first

#define se second

#define pb push_back

const int N = 100005;

int n,e,x,y,a,b,c,p[N];

vector<pii> adj[N];

map<int, int, greater<int>> cost;

unordered_set<int> toX;

vi dijkstra(int des) {

  vi dist(n, LLONG_MAX);

  dist[des] = 0;

  priority_queue<pii, vector<pii>, greater<pii>> pq;

  pq.push({0,des});

  while(!pq.empty()) {

    a = pq.top().se;

    c = pq.top().fi;

    pq.pop();

    for(pii pp:adj[a]) {

      if(c+pp.se<dist[pp.fi]) {

        dist[pp.fi] = c+pp.se;

        pq.push({dist[pp.fi], pp.fi});

      }

    }

  }

  return dist;

}

signed main() {

  ios_base::sync_with_stdio(0);

  cin.tie(0);

  cin >> n >> e;

  rep0(i,n) cin >> p[i];

  cin >> x >> y;

  rep(i,1,e) {

    cin >> a >> b >> c;

    adj[b].emplace_back(a,c);

  }

  vi dist0 = dijkstra(0);

  vi distx = dijkstra(x);

  rep0(i,n) {
      if(distx[i]==LLONG_MAX) continue;
      
      c = dist0[i]-distx[i]-dist0[y];

      cost[c] += p[i];

  }

  int ans = 0, pop = 0;

  for(auto [u, v] : cost) {

      pop+=v;

      ans = max(ans, u*pop);

  }

  cout << ans;

  return 0;

}


