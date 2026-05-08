
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
#define fi first
#define se second
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) // returns 2^i
#define INF LLONG_MAX/4
#define LOG 22LL

struct DSU{
     vector<ll> size, parent;
     DSU(ll n){
	size.resize(n+1);
	parent.resize(n+1);
	for (ll i = 1; i <= n; i++){
	    parent[i] = i;
	    size[i] = 1;
	}
     }
     ll find_ultpar(ll a){
	if (a == parent[a]) return a;
	else {
	    parent[a] = find_ultpar(parent[a]);
	    return parent[a];
	} 
     }
     void unite(ll x, ll y){
	ll ultpar_x = find_ultpar(x), ultpar_y = find_ultpar(y);
	if (size[ultpar_x] < size[ultpar_y]){
		parent[ultpar_x] = ultpar_y;
		size[ultpar_y] += size[ultpar_x];
	}
	else {
		parent[ultpar_y] = ultpar_x;
		size[ultpar_x] += size[ultpar_y];
	}
     }
};
bool comparator(const vll &a, const vll &b){
   return a[2] > b[2]; 
}
vector<vll> kruskalsMST(ll V, vector<vll> &edges) {
    vector<vll> mstedges;
    sort(edges.begin(), edges.end(),comparator);
    
    DSU dsu(V);
    ll count = 0;
    
    for (auto &e : edges) {
        ll x = e[0], y = e[1], w = e[2];
        if (dsu.find_ultpar(x) != dsu.find_ultpar(y)) {
            dsu.unite(x, y);
            mstedges.push_back({x, y, w});
            if (++count == V - 1) break;
        }
    }
    return mstedges;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll V, E, q;
    cin >> V >> E >> q;
    vector<vll> edges(E, vll(3));
    REP(i, 0, E-1) {
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
    }
    vector<vll> mstedges = kruskalsMST(V, edges);
    /*adj.resize(V+1);
    depth.resize(V+1);
    par.assign(V+1, vector<pll>(LOG, {-1,0}));*/
    DSU dsu2(V);
    vll ans(V+1, -1);
    ans[0] = 0;
    ans[1] = 0;
    ll maxsize = 1;
    ll i = 2;
    for (auto &e : mstedges){
        ll u = e[0], v = e[1], w = e[2];
        dsu2.unite(u, v);
        ll ultpar_u = dsu2.find_ultpar(u);
        maxsize = max(maxsize, dsu2.size[ultpar_u]);
        while (i <= maxsize){
                ans[i] = w;
                i++;
        }
    }
    while (q--){
        ll x; cin >> x;
        if (x > V) cout << "-1" << '\n';
        else cout << ans[x] << '\n';
    }
}