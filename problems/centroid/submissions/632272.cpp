#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()

#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) RFOR(i, 0, n)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
#define rev(x) x, vector<x>, greater<x>

int n, m;
vvpii adj;

ll dijkstra(int x) {
	vll dist(n, 2e9);
	priority_queue<rev(pll)> pq;
	pq.push(mp(0ll, x));
	dist[x] = 0;
	while(!pq.empty()) {
		auto [d, u] = pq.top();
		pq.pop();
		if(dist[u] < d) {
			continue;
		}
		int l = adj[u].size();
		REP(i, l) {
			auto [v, w] = adj[u][i];
			if(dist[v] > w + d) {
				dist[v] = w + d;
				pq.push(mp(w + d, v));
			}
		}
	}
	ll res = 0;
	REP(i, n) {
		res += dist[i];
	}
	return res;
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>m;
	adj.resize(n);
	REP(i, m) {
		int a, b, w;
		cin>>a>>b>>w;
		adj[a-1].pushb(mp(b-1, w));
		adj[b-1].pushb(mp(a-1, w));
	}
	ll ans = 2e9;
	REP(i, n) {
		ans = min(ans, dijkstra(i));
	}
	cout<<ans;
}