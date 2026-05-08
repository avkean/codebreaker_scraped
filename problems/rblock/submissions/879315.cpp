#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 

using namespace std;
using namespace __gnu_pbds; 

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define llll __int128
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>	
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

ll n, m;
vector<pll> adj[105];
ll dist[105], nwdist[105];
ll par[105];
void dijkstra(int st, ll dist[]){
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    for (int i=0; i<=n; i++) dist[i] = LLONG_MAX, par[i] = -1;
    dist[st] = 0;

    pq.push({0, st});
    while (!pq.empty()){
        ll dst = pq.top().first, cur = pq.top().second;
        pq.pop();
        if (dist[cur] < dst) continue; //distance is finalized
        for (auto [x, w]: adj[cur]){
            if (dist[x] > dist[cur]+w){
                dist[x] = dist[cur]+w;
                par[x] = cur;
                pq.push({dist[x], x});
            }
        }
    }
}

vector<ll> getPath(int en, ll dist[]){
    vector<ll> path;
    if (dist[en] == LLONG_MAX) return path;

    ll c = en;
    while (c != -1) path.push_back(c), c = par[c];
    reverse(path.begin(), path.end());

    return path;
}

const ll INF = 1e15;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    cin >> n >> m;
    for (int i=0; i<m; i++){
        ll a, b, l; cin >> a >> b >> l;
        adj[a].push_back({b, l});
        adj[b].push_back({a, l});
    }
    for (int i=1; i<=n; i++) sort(adj[i].begin(), adj[i].end());

    dijkstra(1, dist);

    vector<ll> p = getPath(n, dist);

    // for (auto it : p) cout << it << " ";
    // cout << "\n";

    ll d = dist[n];
    ll ans = d;

    for (int i=0; i<p.size()-1; i++){
        ll u = p[i], v = p[i+1];
        const pll pu = {u, 0}, pv = {v, 0};
        ll upos = lower_bound(adj[u].begin(), adj[u].end(), pv)-adj[u].begin();
        ll vpos = lower_bound(adj[v].begin(), adj[v].end(), pu)-adj[v].begin();
        adj[u][upos].second *= 2; adj[v][vpos].second *= 2;

        dijkstra(1, nwdist);
        ans = max(ans, nwdist[n]);
        adj[u][upos].second /= 2, adj[v][vpos].second /= 2;
    }

    cout << ans-d;
    
    return 0;
}