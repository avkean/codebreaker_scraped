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

struct seg {
	int n;
	vll val;
	seg(int size = 0) : n(size) {
		val.assign(4 * n, 0);
	}

	void update(int q, ll v, int ind, int l, int r) {
		if(q > r || l > q)
			return;
		if(q <= l && r <= q) {
			val[ind] = v;
			return;
		}
		int mid = (l + r) / 2;
		update(q, v, 2 * ind, l, mid);
		update(q, v, 2 * ind + 1, mid + 1, r);
		val[ind] = min(val[2 * ind], val[2 * ind + 1]);
	}
	void update(int q, ll v) {update(q, v, 1, 0, n-1);}

	ll query(int ql, int qr, int ind, int l, int r) {
		if(ql > r || l > qr)
			return 1e9;
		if(ql <= l && r <= qr)
			return val[ind];
		int mid = (l + r) / 2;
		return min(query(ql, qr, 2 * ind, l, mid), query(ql, qr, 2 * ind + 1, mid + 1, r));
	}
	ll query(int ql, int qr) {return query(ql, qr, 1, 0, n-1);}
};

vb ans;

void solve(int r, int c, int q, vvi& arr, vector<vector<array<int, 4>>>& qry) {
	seg root(c+1);
	REP(i, 1, r+1) {
		for(int x : arr[i]) {
			root.update(x, i);
		}
		for(auto [t, l, r, d] : qry[i]) {
			int v = root.query(l, r);
			if(v >= t) ans[d] = 1;
		}
	}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int r, c, k, q;
	cin>>r>>c>>k>>q;
	vvi hori(c+1), vert(r+1);
	REP(k) {
		int x, y, t;
		cin>>x>>y>>t;
		if(t == 0) hori[y].pushb(x);
		else vert[x].pushb(y);
	}
	vector<vector<array<int, 4>>> qryh(r+1), qryv(c+1);
	REP(i, q) {
		int t, b, l, r;
		cin>>t>>b>>l>>r;
		qryh[b].pushb({t, l, r, i});
		qryv[r].pushb({l, t, b, i});
	}
	ans.assign(q, 0);
	solve(r, c, q, vert, qryh);
	solve(c, r, q, hori, qryv);
	REP(i, q) {
		cout<<(ans[i] ? "Yes" : "No")<<endl;
	}
}