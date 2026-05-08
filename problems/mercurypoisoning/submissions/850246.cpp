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

int n, q;
int h, w;
vi p, sz;


void init(int n = 0) {
	p.resize(n);
	iota(all(p), 0);
	sz.assign(n, 0);
}

int find(int x) {
	if(p[x] == x) return x;
	return p[x] = find(p[x]);
}

void merge(int a, int b) {
	a = find(a), b = find(b);
	if(a == b) {
		return;
	}
	if (sz[a] < sz[b]) { swap(a, b); }
	p[b] = a;
	sz[a] += sz[b];
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>h>>w>>q;
	n = h * w;
	vi arr(n);
	vpii rk;
	rk.reserve(n);
	REP(i, n) {
		cin>>arr[i];
		rk.pushb({arr[i], i});
	}
	sort(all(rk));
	vector<array<int, 3>> qry(q);
	REP(i, q) {
		int x, y, k;
		cin>>x>>y>>k;
		int ind = (x-1) * w + (y-1);
		qry[i] = {k, ind, i};
	}
	sort(all(qry));
	init(n);
	vi dir = {-1, 0, 1, 0, -1};
	int j = 0;
	vi ans(q);
	REP(i, q) {
		while(j < n && rk[j].fir < qry[i][0]) {
			sz[rk[j].sec] = 1;
			REP(d, 4) {
				int x = rk[j].sec / w, y = rk[j].sec % w;
				// cerr<<x<<' '<<y<<' ';
				x += dir[d], y += dir[d+1];
				// cerr<<x<<' '<<y<<endl;
				if(x >= 0 && x < h && y >= 0 && y < w) {
					int ind = x * w + y;
					// cerr<<rk[j].sec<<' '<<ind<<endl;
					if(sz[ind] != 0) {
						merge(rk[j].sec, ind);
					}
				}
			}
			j++;
		}
		ans[qry[i][2]] = sz[find(qry[i][1])];
	}
	// REP(i, n) {
	// 	cerr<<sz[find(i)]<<endl;
	// }
	REP(i, q) {
		cout<<ans[i]<<endl;
	}
}