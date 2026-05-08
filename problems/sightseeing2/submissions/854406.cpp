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
const bool dbg = 0;
const bool tc = 0;


template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

/////////////////

const ll maxn = 50005;

ll setsize[maxn], link[maxn];
ll ans[maxn];

struct edge {
	
	ll x, y, w;
	edge(ll x, ll y, ll w): x(x), y(y), w(w) {}
	
};

bool cmp(edge a, edge b) {
	return a.w > b.w;
}

ll find(ll x) {
	
	if (x != link[x]) link[x] = find(link[x]);
	return link[x];
	
}

void unite(ll a, ll b) {
	
	a = find(a);
	b = find(b);
	
	if (setsize[a] < setsize[b]) swap(a,b);
	setsize[a] += setsize[b];
	link[b] = a;
	
	return;
	
}

void solve() {
	
	ll v, e, q;
	cin >> v >> e >> q;
	
	rep(i,1,v+1) {
		setsize[i] = 1;
		link[i] = i;
		ans[i] = -1;
	}
	
	vector<edge> edges;
	rep(i,0,e) {
		ll a, b, w;
		cin >> a >> b >> w;
		edges.eb(a, b, w);
	}
	
	sort(all(edges), cmp);
	debug(edges[0].w);
	
	ll prev = 0;
	ll cnt = 0;
	for (auto u : edges) {
		
		if (find(u.x) != find(u.y)) unite(u.x, u.y);
		ll curr = setsize[find(u.x)];
		while (prev <= curr) {
			ans[prev++] = u.w;
		}
		
		if (cnt == v-1) break;
	}
	
	rep(i,0,q) {
		ll m;
		cin >> m;
		cout << ans[m] << '\n';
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
