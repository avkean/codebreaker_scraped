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



ll n, k;
int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	cin >> n >> k;
	vll is_lonely_like_me(n, 0);
	for (ll i=0; i<k; i++) {
		ll fellow_loner;
		cin >> fellow_loner;
		fellow_loner--;
		is_lonely_like_me[fellow_loner] = 1;
	}
	
	vll ppl_unlike_me;
	for (ll i=0; i<n; i++) {
		if (!is_lonely_like_me[i]) ppl_unlike_me.eb(i+1);
	}
	
	ll m = ppl_unlike_me.size();
	cout << max(m-1, 0LL) << "\n";
	for (ll i=1; i<m; i++) {
		cout << ppl_unlike_me[i-1] << " " << ppl_unlike_me[i] << "\n";
	}
	
	return 0;
}
