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
#define REP(i, n) FOR(i, 0, int(n))
#define RREP(i, n) RFOR(i, 0, int(n))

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

void solve() {
	int n, k;
	cin>>n>>k;
	pii start;
	//we are switching order of r and e
	cin>>start.sec>>start.fir;
	n--;
	vpii router(n);
	REP(i, n) {
		cin>>router[i].sec>>router[i].fir;
	}
	sort(all(router), [](const pii& a, const pii& b) {
		return a.fir + a.sec > b.fir + b.sec;
	});
	if(k <= start.sec) {
		cout<<"YES\n";
		return;
	}
	else if(k > start.fir + start.sec) {
		cout<<"NO\n";
		return;
	}
	k -= start.fir;
	pqpii pq;
	int j = 0;
	while(true) {
		while(j < n && router[j].fir + router[j].sec >= k) {
			pq.push(router[j++]);
		}
		//cerr<<k;
		if(pq.empty()) {
			cout<<"NO\n";
			return;
		}
		pii cur = pq.top();
		pq.pop();
		if(k <= cur.sec) {
			cout<<"YES\n";
			return;
		}
		k -= cur.fir;
	}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--) {
		solve();
	}
}