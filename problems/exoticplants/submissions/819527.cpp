#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
using tll = tuple<ll, ll, ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i))
#define INF LLONG_MAX/4
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, e, k; cin >> n >> e >> k;
    ll start, fin; cin >> start >> fin;
    vector<vector<pll>> adj(n);
    while(e--){
	ll u, v, w; cin >> u >> v >> w;
	adj[u].push_back({v, w});
	adj[v].push_back({u, w});
    }
    
    vector<vll> dist(n, vector<ll> (k+1, INF));
    dist[start][0] = 0;
    priority_queue<tll, vector<tll>, greater<tll>> pq; // {dist, node, used}
    pq.emplace(0, start, 0);
    while(!pq.empty()){
	auto[d, u, used] = pq.top();
	pq.pop();
	if (dist[u][used] < d) continue;
	for(auto[v, w] : adj[u]){
		if (d + w < dist[v][used]){
			dist[v][used] = d + w;
			pq.emplace(d+w, v, used);
		}
		if (d < dist[v][used+1] && used < k){
			dist[v][used + 1] = d;
			pq.emplace(d, v, used + 1);
		}
	}
    }
    ll ans = INF;
    REP(i, 0, k){
	ans = min(ans, dist[fin][i]);
    }
    cout << ans;
}