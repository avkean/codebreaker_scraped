#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll n, m;
vector < pair <ll, ll> > adjList[105];
vector < pair <ll, pair <ll, ll> > > edges;

int main(){
  cin >> n >> m;
  
  for (ll i = 0; i < m; ++i){
    ll a, b, l;
    cin >> a >> b >> l;
    adjList[a].push_back({b, l});
    adjList[b].push_back({a, l});
    edges.push_back({a, {b, l}});
  }
  
  vector <ll> dist1(n+1, LLONG_MAX), distN(n+1, LLONG_MAX);
  dist1[1] = 0; distN[n] = 0;
  priority_queue < pair <ll, ll>,
  vector < pair <ll, ll> >,
  greater < pair <ll, ll> > > pq;
  pq.push({0, 1});
  while (!pq.empty()){
    ll curNode = pq.top().second, potential = pq.top().first;
    pq.pop();
    if (potential > dist1[curNode]) continue;
    for (auto [adj, weight] : adjList[curNode]){
      if (dist1[curNode] + weight < dist1[adj]){
        dist1[adj] = dist1[curNode] + weight;
        pq.push({dist1[adj], adj});
      }
    }
  }
  
  while (!pq.empty()) pq.pop();
  pq.push({0, n});
  while (!pq.empty()){
    ll curNode = pq.top().second, potential = pq.top().first;
    pq.pop();
    if (potential > distN[curNode]) continue;
    for (auto [adj, weight] : adjList[curNode]){
      if (distN[curNode] + weight < distN[adj]){
        distN[adj] = distN[curNode] + weight;
        pq.push({distN[adj], adj});
      }
    }
  }
  
  ll orig = dist1[n];
  ll maxDiff = 0;

for (auto &e : edges){
    ll a = e.first;
    ll b = e.second.first;
    ll l = e.second.second;

    // double edge
    for (auto &x : adjList[a])
        if (x.first == b && x.second == l){
            x.second *= 2;
            break;
        }
    for (auto &x : adjList[b])
        if (x.first == a && x.second == l){
            x.second *= 2;
            break;
        }

    // run dijkstra
    vector<ll> dist(n+1, LLONG_MAX);
    dist[1] = 0;

    priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<>> pq;
    pq.push({0,1});

    while (!pq.empty()){
        auto [d,u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;

        for (auto [v,w] : adjList[u]){
            if (dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    maxDiff = max(maxDiff, dist[n] - orig);

    // restore edge
    for (auto &x : adjList[a])
        if (x.first == b && x.second == 2*l){
            x.second /= 2;
            break;
        }
    for (auto &x : adjList[b])
        if (x.first == a && x.second == 2*l){
            x.second /= 2;
            break;
        }
}
  
  cout << maxDiff << "\n";
}