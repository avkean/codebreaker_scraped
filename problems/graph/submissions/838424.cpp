#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second
#define ii pair<ll, ll>
#define iii tuple<ll, ll, ll>
#define vll vector<ll>
#define eb emplace_back

#define rep(i,a,b) for (ll i = (a); i<(b); i++)
#define reps(i,a,b,c) for (ll i = (a); i<=(b); i+=c)
#define backrep(i,a,b) for (ll i = (a); i>(b); i--)
#define backreps(i,a,b,c) for (ll i = (a); i>=(b); i-=c)
#define each(i,j) for (auto i : j)
#define all(x) (x).begin(), (x).end()


const ll MOD = 1e9+7;
const bool dbg = 1;
const bool tc = 0;


template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

/////////////////

const ll maxn = 2e5;

ll link[maxn], setsize[maxn];
vector<ii> adjlist[maxn];

ll find(ll x) {
	if (link[x] != x) link[x] = find(link[x]);
	return link[x];
}

void unite(ll a, ll b) {
	a = find(a);
	b = find(b);
	if (setsize[a] < setsize[b]) swap(a, b); // O log n
	setsize[a] += setsize[b];
	link[b] = a;
}

struct edge {
	
	ll x, y, w;
	edge(ll x, ll y, ll w): x(x), y(y), w(w) {};
	
};

bool cmp(edge a, edge b) {
	return a.w < b.w;
}

ii twok[maxn][20]; // intialise twok[root][0] to twok[root][19] as {-1, -1}
ll depth[maxn];

void dfs(ll s, ll e) {
	
	depth[s] = depth[e] + 1;
	
	for (ll k = 0; k < 19; k++) {
		if (twok[s][k].f == -1) twok[s][k+1] = twok[s][k];
		else {
			twok[s][k+1].f = twok[twok[s][k].f][k].f;
			twok[s][k+1].s = max(twok[s][k].s, twok[twok[s][k].f][k].s);
		}
	}
    
   	for (auto [u, wu] : adjlist[s]) {
		if(u == e) continue;
		twok[u][0] = {s, wu};
		dfs(u, s);
	}
}

ii kpar(ll x, ll k){
	// k-th ancestor and max weight
	ll maxW = 0;
	for(ll j=0; j<20; j++){
		if (x==-1) break;
		if (k & (1<<j)) {
			maxW = max(maxW, twok[x][j].s);
			x=twok[x][j].f;
		}
	}
	
	return {x, maxW};
}

ii lca(ll a, ll b){
	ll curr_dist = 0;
	if (depth[a] < depth[b]) swap(a,b);
	tie(a, curr_dist) = kpar(a, depth[a] - depth[b]);
	if (a == b) return {a, curr_dist}; // edge case where b is an ancestor of a
    
	for (ll k=19; k>=0; k--){
		if (twok[a][k].f != twok[b][k].f) {
			curr_dist = max(curr_dist, twok[a][k].s);
			a = twok[a][k].f;
			curr_dist = max(curr_dist, twok[b][k].s);
			b = twok[b][k].f;
		}
	}
	
	curr_dist = max(curr_dist, twok[a][0].s);
	curr_dist = max(curr_dist, twok[b][0].s);
	
	return {twok[a][0].f, curr_dist};
}

void solve() {
   
   ll n, m;
   cin >> n >> m;
   
   rep(i,1,n+1) {
	   link[i] = i;
	   setsize[i] = 1;
   }
   
   vector<edge> edges;
   rep(i,0,m) {
	   ll a, b, c;
	   cin >> a >> b >> c;
	   edges.eb(a, b, c);
   }
   sort(all(edges), cmp);
   
   ll cnt=0, idx=0, cost=0;
   while (cnt < n-1) {
	   auto [a, b, c] = edges[idx++];
	   if (find(a) == find(b)) continue;
	   cnt++;
	   cost += c;
	   unite(a, b);
	   adjlist[a].eb(b, c);
	   adjlist[b].eb(a, c);
   }
   
   rep(i,0,20) twok[1][i] = {-1, -1};
   dfs(1, -1);
   
   ll q;
   cin >> q;
   
   while (q--) {
	   ll s, t;
	   cin >> s >> t;
	   auto [max_edge, w] = lca(s, t);
	   cout << cost - w << '\n';
   }
   
   return;
}


int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
   
    ll t;
    if (tc) cin >> t;
    else t=1;
   
    while (t--) solve();
   
    return 0;
}
