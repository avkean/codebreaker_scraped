/*
⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡦⠀⢰⠀⠀⠀⢆⠐⢄⣀⠀⠀⡖⣶⡀⠀⠀⠀⣶⢠⡶⠀⠀⣰⠀⡰⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢣⢌⠸⠦⡀⠀⠘⡦⠈⠻⢦⣀⠀⣏⠓⣿⠀⣰⢹⡇⡿⠀⡰⡿⡼⢀⠠⠤⢄⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢄⣄⠤⠀⠠⠶⣄⡒⠽⣭⠁⢚⠊⠢⣄⠙⠇⠈⠂⢈⢷⣼⣸⡷⡸⡧⠟⠊⠁⠀⠀⠀⠀⠈⠢⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⢀⡠⢄⣀⠬⠅⢤⣀⢄⣀⡀⠀⠱⣃⠘⢕⣄⠙⠀⠈⠑⠠⠀⠀⢀⠑⠈⠻⡄⠏⠀⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠢⡀⠀⠀
⠀⠀⠀⢀⠠⢌⢄⠆⠠⢤⠤⠄⠒⠱⢠⡙⢴⡂⠙⢥⡀⠈⠆⠀⠁⢝⣄⠀⠀⢸⡇⠀⢸⠀⡆⠀⠀⠀⠀⡸⡔⣢⡞⠀⠀⠀⠀⡇⠀⠀
⠀⠀⠀⠀⠀⠀⠥⣊⣥⣶⡉⠈⠫⠔⢠⠃⠋⡳⠀⠀⢄⠀⠀⢱⣄⠀⢟⡆⠀⢸⡇⠀⡏⢰⠇⠀⠀⠀⠀⠁⠉⠈⠀⠀⠀⠀⠀⠃⠀⠀
⠀⠀⠀⠀⠀⠀⢀⠠⠛⠴⢭⣳⢆⠀⢱⢎⢀⠈⠣⠀⢡⡆⠀⠀⢯⣦⡸⠳⠀⢼⠁⣼⣡⡣⡃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡁⠀⠀
⠀⣀⠀⠀⢀⠔⣓⣉⣀⠡⡄⠀⠑⢃⣀⠂⠢⠑⠆⣄⠈⢟⢄⠀⠀⢳⡇⠀⠀⡘⠠⠸⡌⣐⡇⠀⠀⠀⢀⢗⢧⣚⣆⡀⠀⠀⠀⡄⠀⠀
⠀⠙⢖⠤⠫⣅⣀⣐⡈⠡⢀⣀⠀⠐⠩⠌⣓⢬⡂⠙⠷⣄⠙⠀⠀⠀⠑⠀⡐⠁⠀⠀⠈⣍⢗⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⠁⠀⠀
⠀⠀⠈⠿⡤⠤⢔⢥⠲⠑⠈⡀⡤⠔⠈⠀⠀⠈⣉⠦⢄⠠⠈⠀⠀⢀⣠⣺⠗⠀⠀⠀⠀⣿⠀⡗⣦⢀⡀⠀⠀⠀⠀⠀⣀⡔⠁⠀⠀⠀
⠀⠀⠀⣠⢔⠗⠇⡃⠡⣆⡷⠑⡠⠁⠀⣠⡲⠓⠂⠉⠀⠀⠀⡴⠚⢁⣧⠎⠀⡠⠐⠊⢀⠿⠐⢛⡘⡐⠘⣽⠎⠘⣏⠹⡫⡔⠋⠀⠀⠀
⠀⠀⡜⡡⢥⠖⣋⠴⣚⣡⡄⡖⠀⡌⡨⠂⢀⢤⡤⢒⠂⡩⠊⣀⡴⡫⠂⡀⢠⡊⡤⠀⣁⠌⣀⠰⠑⠁⢺⡘⡼⠡⠙⣦⠱⣷⡀⠀⠀⠀
⠀⠐⠏⠠⡱⢁⠼⠾⠓⣴⡫⢁⠾⢟⠄⠑⣡⡞⠠⣡⠎⣠⣪⠎⣋⣄⣠⠆⣫⠞⣠⢾⣞⡰⡅⡏⡄⡆⣈⣇⡇⣿⢱⡈⣷⢌⢧⠀⠀⠀
⠀⠀⠀⢈⠷⣁⡠⢴⢾⢫⠈⣾⣯⡷⣗⡡⢺⠡⡑⡁⠾⣋⢵⠚⢉⣼⢣⢎⠈⡔⠡⢢⠯⢱⣵⡇⡇⡇⡼⠠⢁⡥⣾⣱⢿⠀⠙⠂⠀⠀
⠀⠀⠀⠀⢾⠉⢠⣵⢫⣿⣯⡟⡇⣿⡏⠑⢻⣭⣭⡕⠎⠠⣧⠂⣾⠁⠁⠂⠌⠰⠁⣿⠣⡇⣿⠃⢴⠰⠁⣧⡟⣼⢱⢸⣾⠀⠀⠀⠀⠀
⠀⠀⠀⠀⣼⠶⡫⠋⣫⣿⢌⢧⠃⣽⠁⣰⡿⢞⣏⡐⠀⠀⠁⣼⠣⠁⣼⢣⡤⠁⢀⣯⣶⠠⢿⡇⢰⣓⣼⠏⡐⣉⡌⣿⠆⠀⠀⠀⠀⠀
⠀⠀⠀⠀⢀⠤⠮⢸⣝⢳⡉⣼⡽⡟⠺⣵⣭⣧⣧⠍⡉⠓⢦⡧⠁⠀⠷⣂⠿⠚⢉⣸⣥⣤⣬⣷⢸⢇⡻⠀⣷⣈⡷⡹⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⢠⡟⢡⡇⣡⡿⡇⠣⠀⢳⠀⠣⠘⠭⢻⡄⠈⠇⠀⠀⠠⡇⠀⢀⡟⠫⠝⠖⠁⡼⣸⢶⡇⠀⠾⡛⡵⡈⠣⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⢸⠷⣿⢇⢇⠀⠀⠀⠁⠀⠐⠂⠊⠙⠙⠁⠀⠀⠀⠀⠰⠮⠒⠂⠂⠀⠈⢡⢻⠈⠀⠏⣼⠀⠈⡇⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⠟⠉⢺⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠊⠘⠀⣸⣼⢻⡀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⠃⡿⠸⠃⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡏⠐⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡧⡀⠀⠀⠀⠀⠀⠀⠀⠈⠓⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⡎⢆⠀⠀⠤⠀⣀⡀⢀⣀⣀⣀⢀⣀⡀⠠⠄⠀⢀⠔⢡⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⠶⠀⠳⡀⠀⠀⠈⠘⠵⠶⠶⠶⠞⠃⠀⠀⢀⠔⠁⣰⣿⠇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣺⠠⠀⠀⠹⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡴⠁⠀⢀⠟⣽⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⣴⣾⣿⠀⢪⢄⠀⠹⡗⢤⡀⠀⠀⠀⠀⣀⡴⡟⠁⠀⠀⠀⠀⣧⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⢀⣠⣤⣾⣿⣿⣿⣿⣿⣆⠈⢟⣆⠀⠹⡄⠀⠈⠉⠉⢉⣵⠞⠁⢠⢖⠀⠀⢠⣿⣿⣷⣤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⣀⣠⣤⣶⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣼⡼⡀⠀⠰⡝⢷⡢⠂⢨⠋⢀⡴⣁⠼⠀⣠⣼⣿⣿⣿⣿⣿⣷⣶⣤⣀⠀⠀⠀⠀⠀⠀
⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣤⣄⣙⡗⠁⠀⠁⢀⣾⣥⣴⣶⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣶⣤⣀⡀⠀
⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿
*/
// Nah, I'd Win.

#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<ll> vll;
typedef pair<ll, ll> pll;
typedef vector<pll> vpll;
typedef tuple<ll, ll, ll> tll; // use auto[a, b, c]

typedef priority_queue<ll, vll, greater<ll>> min_heap;
typedef priority_queue<ll> max_heap;

typedef priority_queue<pll, vpll, greater<pll>> pmin_heap;
typedef priority_queue<pll> pmax_heap;

#define f first
#define s second
#define eb emplace_back
#define ef emplace_front
#define pb pop_back
#define pf pop_front

const bool dbg = true;
const ll INF = LLONG_MAX;
const ll MOD = 1e9 + 7;

template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

// JC will be good rng trust trust
// im ngl i feel a bit tired these days
// if i rlly dont get the most below statement
// i rlly dont know whats going to happen to me 
// good jc rng pls



ll n, Q;

void dfs(ll node, ll parent, vector<vll> &twok, vector<vll> &adj) {
	for (ll k=0; k<19; ++k) {
		if (twok[node][k] == -1) break;
		twok[node][k+1] = twok[twok[node][k]][k];
	}
	for (ll it : adj[node]) {
		if (it != parent) {
			twok[it][0] = node;
			dfs(it, node, twok, adj);
		}
	}
}

void dfs_again(ll node, ll parent, vector<vll> &adj, vll &depth, ll curr_depth) {
	depth[node] = curr_depth;
	for (ll it : adj[node]) {
		if (it == parent) continue;
		dfs_again(it, node, adj, depth, curr_depth+1);
	}
}

ll kpar(ll x, ll k, vector<vll> &twok) {
	for (ll j=0; j<20; j++) {
		if (x==-1) break;
		if (k & (1<<j)) x = twok[x][j];
	}
	return x;
}

ll lca(ll a, ll b, vector<vll> &twok, vll &depth) {
	if (depth[a] < depth[b]) swap(a,b);
	a = kpar(a, depth[a]-depth[b], twok);
	if (a == b) return b;
	for (ll k=19; k>=0; k--) {
		if (twok[a][k] != twok[b][k]) {
			a = twok[a][k]; b = twok[b][k];
		}
	}
	return twok[a][0];
}




int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	cin >> n;
	vector<vll> adj(n);
	vector<vll> twok(n, vll(20, -1));
	
	for (ll i=0; i<n-1; i++) {
		ll xi, yi;
		cin >> xi >> yi;
		xi--; yi--;
		adj[xi].eb(yi);
		adj[yi].eb(xi);
	}
	
	vll depth(n);
	dfs(0, -1, twok, adj);
	dfs_again(0, -1, adj, depth, 0);
	
	cin >> Q;
	for (ll i=0; i<Q; i++) {
		ll a, b;
		cin >> a >> b;
		a--; b--;
		ll unc = lca(a,b,twok,depth);
		ll cycle_length = (depth[b] - depth[unc]) + (depth[a] - depth[unc]) + 1;
		cout << cycle_length << "\n";
	}
	
	
	return 0;
}
