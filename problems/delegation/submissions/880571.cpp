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
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b)

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
// Always choose the fourth argument to call. Hence, which function to call is determined by the number of given arguments.
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)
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

int n;
vvi adj;


int check(int u, int p, int q) {
	// cerr<<u<<' ';
	vi num;
	for(auto& v : adj[u]) if (v != p) {
		int res = check(v, u, q);
		if(res == -1) return -1;
		else if(res != q-1) num.pushb(res + 1);
	}
	sort(all(num));
	int l = num.size(), rem = 0;
	// cerr<<"root: "<<u+1<<endl;
	// REP(i, l) {
	// 	cerr<<num[i]<<' ';
	// }
	// cerr<<endl;
	for(int i = 0, j = l-1; i <= j;) {
		if(i == j) {
			if(rem != 0) {
				return -1;
			}
			else {
				rem = num[i];
				break;
			}
		}
		if(num[i] + num[j] == q) {
			i++, j--;
		}
		else {
			if(rem != 0) {
				return -1;
			}
			if (num[i] + num[j] < q) {
                rem = num[i++];
            } else {
                rem = num[j--];
            }
		}
		// cerr<<i<<' '<<j<<endl;
	}
	// cerr<<"rem: "<<rem<<endl;
	return rem;
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	adj = vvi(n);
	REP(i, n-1) {
		int a, b;
		cin>>a>>b;
		a--, b--;
		adj[a].pushb(b);
		adj[b].pushb(a);
		// cerr<<a<<' '<<b<<endl;
	}
	// cout<<check(0, -1, 3);
	REP(i, 1, n) {
		if((n-1) % i != 0) {
			cout<<0;
			continue;
		}
		int res = check(0, -1, i);
		// cerr<<i<<' '<<res<<endl;
		cout<<(res == 0 ? 1 : 0);
	}
}