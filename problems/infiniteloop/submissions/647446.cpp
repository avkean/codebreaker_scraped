#include<bits/stdc++.h>
using namespace std;

#define MOD 1000000007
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
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	ll x;
	cin>>n>>x;
	vll arr(n);
	REP(i, n) {
		cin>>arr[i];
	}
	vvpll prev(n);
	REP(i, n) {
		int nex = (i + arr[i]) % n;
		prev[nex].pushb(mp(i, arr[i]));
	}
	vll res;
	ll cir = -1;
	function<void(int, ll)> dfs = [&](int u, ll sum) {
		res.pushb(sum);
		for(auto [v, w] : prev[u]) {
			if(v == x % n) {
				cir = sum + w;
				continue;
			}
			dfs(v, sum + w);
		}
	};
	dfs(x % n, 0);
	ll ans = 0;
	REP(i, res.size()) {
		if(cir == -1) {
			ans += (x >= res[i]);
		}
		else {
			if(x < res[i]) {
				continue;
			}
			ans += (x - res[i]) / cir + 1;
		}
	}
	cout<<ans;
}