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

	// ok if i still rmb the editorial its smthing like
	// bsta + dijkstra
	// each red and blue cell has 4 different possible states, so that makes up like 16 different possible states for each cell ig-?
	// for edge case k can be arbitrarily large, it means that i can follow the policy's direction at all times and I won't die
	// wait for arbitrarily large actly since r <= 1e9 you can js set k to be 1e9 cause if thats still possible then wow everything is possible
	// for edge case not possible, just check if k=0 is possible wait nvm bsta alr covers this im an idiot
	// let hi = LLONG_MAX, lo = 0
	// JC life will actly be good guys trust
	// i will ac this problem first try 🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥🔥
	
	
	//  > is 0, v is 1, < is 2, ^ is 3 also in the binary format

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
const int turn = 0b100;

template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

// JC will be good rng trust trust
// jjj stop snooping i CAN SEE YOU YK


ll h, w, a, b, r;
vpll arrow_dir = { {0, 1}, {1, 1}, {0, -1}, {1, -1}  }; // 0 means x-direction, 1 means y-direction
pll node_grid(ll node) { // node 0 is the top left corner
	ll r = node / (w);
	ll c = (node % w);
	
	return make_pair(c, r);
}

ll grid_node(pll coords) { // to turn a square coords into number so can use a 1D array
	ll x_coord = coords.f+1;
	ll y_coord = coords.s+1;
	
	ll node_num = (y_coord-1)*w + x_coord - 1; // -1 because node 0 is the top left node
	return (node_num);
}


// State for each path taken
struct State {
	ll node, reward;
	int red_bitmask, blue_bitmask; //  2 bits each to describe rotation
	
	State(ll node, ll reward, int red_bitmask, int blue_bitmask) : 
	node(node), reward(reward), red_bitmask(red_bitmask), blue_bitmask(blue_bitmask) {}
};

// prioritise cost for all states
struct cmp {
	bool operator()(State ab, State ba) {
		return ab.reward > ba.reward;
	}
};

bool in_grid(ll x, ll y) {
	if (0 <= y && y < h && 0 <= x && x < w) return true;
	return false; 
}

bool isValid_dijkstra(ll k, vector<vll> &arrow_grid, vector<vector<char>> &colour_grid, vector<vll> &state_visit) {
	priority_queue<State, vector<State>, cmp> pq;
	ll start_node = grid_node(make_pair(a, b));
	ll start_red_mask = 0b00;
	ll start_blue_mask = 0b00;
	pq.push(State(start_node,0,start_red_mask, start_blue_mask));
	
	bool is_possible = false;
	while (!pq.empty()) {
		ll curr_node = pq.top().node;
		ll curr_rew = pq.top().reward;
		int curr_red = pq.top().red_bitmask;
		int curr_blue = pq.top().blue_bitmask;
		
		ll curr_rot = curr_red*4 + curr_blue; // turn it into a number from 0 to 15
		ll x_coord = node_grid(curr_node).f;
		ll y_coord = node_grid(curr_node).s;
		
		pq.pop();
		
		//  > is 0, v is 1, < is 2, ^ is 3 also in the binary format
		if (state_visit[curr_node][curr_rot] != INF) continue; // less rew path exists
		state_visit[curr_node][curr_rot] = curr_rew;
		
		vll dir(2);
		dir[0] = -1;
		dir[1] = 1;
		
		int next_red = curr_red;
		int next_blue = curr_blue;
		if (colour_grid[x_coord][y_coord] == 'R') next_blue++; // see which rot to change
		else next_red++;
		next_red = next_red % turn;
		next_blue = next_blue % turn;
		
		ll og_ar = arrow_grid[x_coord][y_coord];
		if (colour_grid[x_coord][y_coord] == 'R') og_ar = (og_ar + next_red) % 4;
		else if (colour_grid[x_coord][y_coord] == 'B') og_ar = (og_ar + next_blue) % 4;
		pll curr_arrow = arrow_dir[og_ar];
		
		for (ll i=0; i<=1; i++) {
			for (ll it : dir) {
				
				ll next_x = x_coord;
				ll next_y = y_coord;
				
				ll add_rew = k;
				if (i == curr_arrow.f && it == curr_arrow.s) add_rew = 1;
				
				if (i==0) next_x += it;
				else next_y += it;
				
				if (!in_grid(next_x, next_y)) continue; // can't go out of bounds lol
				
				ll next_node = grid_node({next_x, next_y});
				pq.push(State(next_node, curr_rew+add_rew ,next_red, next_blue));
			}
		}
		
	}
	
	
	for (ll x=0; x<w; x++) {
		for (ll y=0; y<h; y++) {
			ll res = INF;
			if (x == a && y == b) continue; // robot no need to move
			
			ll node_num = grid_node(make_pair(x,y));
			for (ll it : state_visit[node_num]) res = min(res, it);
			if (res >= r) return false;
		}
	}
	return true;
}

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	cin >> h >> w >> b >> a >> r;
	vector<vll> arrow_grid(w, vll(h));
	for (ll j=0; j<h; j++) {
		for (ll i=0; i<w; i++) {
			char arrow;
			cin >> arrow;
			if (arrow == '>') arrow_grid[i][j] = 0;
			if (arrow == 'v') arrow_grid[i][j] = 1;
			if (arrow == '<') arrow_grid[i][j] = 2;
			if (arrow == '^') arrow_grid[i][j] = 3;
		}
	}
	
	vector<vector<char>> colour_grid(w, vector<char>(h));
	for (ll j=0; j<h; j++) {
		for (ll i=0; i<w; i++) {
			char colour;
			cin >> colour;
			colour_grid[i][j] = colour;
		}
	}
	
	
	ll lo = 0, hi = r, best = -1;
	while (lo <= hi) {
		vector<vll> state_visit(h*w, vll(16, INF));
		ll m = (lo+hi)/2;
		if (isValid_dijkstra(m, arrow_grid, colour_grid, state_visit)) {
			best = m;
			lo = m+1;
		}
		else {
			hi = m-1;
		}
	}
	if (best == r) cout << -2 << "\n";
	else cout << best << "\n";
	
	return 0;
}
