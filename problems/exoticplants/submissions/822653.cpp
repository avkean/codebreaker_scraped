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
// jjj stop snooping i CAN SEE YOU YK
// hi jjj do you like someone o_OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
// im here to annoy you since you decided to snoop
// good jc rng pls

ll n, m, k, s, t;

ll dijkstra(vector<vpll> &adj) {
	vector<vll> dist(n, vll(k+1, -1));
	priority_queue<pair<ll, pll>, vector<pair<ll, pll>>, greater<pair<ll, pll>>> pq; // cost, {curr_node, teleports used}
	pq.emplace(0, pll{s, 0});
	
	while (!pq.empty()) {
		ll curr_cost = pq.top().f;
		ll curr_node = pq.top().s.f;
		ll curr_tele = pq.top().s.s;
		
		// debug(curr_cost, curr_node, curr_tele);
		
		pq.pop();
		if (dist[curr_node][curr_tele] != -1) continue;
		dist[curr_node][curr_tele] = curr_cost;
		
		for (pll it : adj[curr_node]) {
			
			ll next_node = it.f;
			ll next_cost = it.s;
			if (dist[next_node][curr_tele] == -1) pq.emplace(next_cost+curr_cost, pll{next_node, curr_tele});
			if (curr_tele < k && dist[next_node][curr_tele+1] == -1) pq.emplace(curr_cost, pll{next_node, curr_tele+1}); // teleport
		}
	}
	
	ll ans = INF;
	for (ll i=0; i<=k; i++) {
		if (dist[t][i] != -1) ans = min(ans, dist[t][i]);
	}
	return ans;
}


int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	cin >> n >> m >> k >> s >> t;
	
	vector<vpll> adj(n);
	for (ll i=0; i<m; i++) {
		ll ui, vi, wi;
		cin >> ui >> vi >> wi;
		adj[ui].eb(vi, wi);
		adj[vi].eb(ui, wi);
	}
	cout << dijkstra(adj) << "\n";
	
	return 0;
}
