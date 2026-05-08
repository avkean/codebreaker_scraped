#include <bits/stdc++.h>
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

const int inf = 1e9;

struct node {
	int n;
	vi val;
	node(int size = 0) : n(size) {
		val.assign(4 * n, -inf);
	}
	void update(int q, int v, int ind = 1, int l = 0, int r = -1) {
		if(r == -1) {
			r = n-1;
		}
		if (q > r || l > q)
			return;
		if (q <= l && r <= q) {
			val[ind] = v;
			return;
		}
		int mid = (l + r) / 2;
		update(q, v, 2 * ind, l, mid);
		update(q, v, 2 * ind + 1, mid + 1, r);
		val[ind] = max(val[2 * ind], val[2 * ind + 1]);
	}
	int query(int ql, int qr, int ind = 1, int l = 0, int r = -1) {
		if(r == -1)
			r = n-1;
		if (ql > r || l > qr)
			return -inf;
		if (ql <= l && r <= qr)
			return val[ind];
		int mid = (l + r) / 2;
		return max(query(ql, qr, 2 * ind, l, mid), query(ql, qr, 2 * ind + 1, mid + 1, r));
	}
};

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, q;
	cin>>n>>q;
	vi arr(n);
	REP(i, n) {
		cin>>arr[i];
	}
	node up(n);
	node down(n);
	auto check = [&](int i) {
		if(i < 0 || i >= n-1) {
			return;
		}
		up.update(i, -inf);
		down.update(i, -inf);
		if(arr[i] < arr[i+1]) {
			up.update(i, i);
			//cerr<<i<<' ';
		}
		if(arr[i] > arr[i+1]) {
			down.update(i, -i);
			//cerr<<-i<<' ';
		}
	};
	REP(i, n-1) {
		check(i);
	}
	REP(i, q) {
		int op, l, r;
		cin>>op>>l>>r;
		if(op == 0) {
			int a = up.query(l, r-1), b = -down.query(l, r-1);
			//cerr<<a<<' '<<b<<endl;
			cout<<(a <= b ? "Yes\n" : "No\n");
		}
		else {
			arr[l] = r;
			check(l-1); check(l);
		}
	}
}