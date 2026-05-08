#include "game_ioi13.h"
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

ll gcd2(ll X, ll Y) {
	if(X < 0) X = -X;
	if(Y < 0) Y = -Y;
	while(Y != 0) {
		ll tmp = X % Y;
		X = Y;
		Y = tmp;
	}
	return X;
}

int row_count, col_count, outer_count, inner_count;
int root;
bool swapped_axes;
vector<int> xlft, xrgt, xseg;
vector<int> ylft, yrgt, ykey;
vector<ll> yval, ygcd;

unsigned priority_y(int x) {
	unsigned z = (unsigned)x + 0x9e3779b9u;
	z ^= z >> 16;
	z *= 0x7feb352du;
	z ^= z >> 15;
	z *= 0x846ca68bu;
	z ^= z >> 16;
	return z;
}

int new_x_node() {
	xlft.push_back(0);
	xrgt.push_back(0);
	xseg.push_back(0);
	return (int)xlft.size() - 1;
}

int new_y_node(int key, ll val) {
	ylft.push_back(0);
	yrgt.push_back(0);
	ykey.push_back(key);
	yval.push_back(val);
	ygcd.push_back(val);
	return (int)ykey.size() - 1;
}

void pull_y(int cur) {
	ygcd[cur] = gcd2(yval[cur], gcd2(ygcd[ylft[cur]], ygcd[yrgt[cur]]));
}

int rotate_right(int cur) {
	int nxt = ylft[cur];
	ylft[cur] = yrgt[nxt];
	yrgt[nxt] = cur;
	pull_y(cur);
	pull_y(nxt);
	return nxt;
}

int rotate_left(int cur) {
	int nxt = yrgt[cur];
	yrgt[cur] = ylft[nxt];
	ylft[nxt] = cur;
	pull_y(cur);
	pull_y(nxt);
	return nxt;
}

int update_y(int cur, int key, ll val) {
	if(cur == 0) {
		return new_y_node(key, val);
	}
	if(key == ykey[cur]) {
		yval[cur] = val;
		pull_y(cur);
		return cur;
	}
	if(key < ykey[cur]) {
		ylft[cur] = update_y(ylft[cur], key, val);
		if(priority_y(ykey[ylft[cur]]) > priority_y(ykey[cur])) {
			cur = rotate_right(cur);
		}
	} else {
		yrgt[cur] = update_y(yrgt[cur], key, val);
		if(priority_y(ykey[yrgt[cur]]) > priority_y(ykey[cur])) {
			cur = rotate_left(cur);
		}
	}
	pull_y(cur);
	return cur;
}

ll query_y(int cur, int l, int r, int s, int e) {
	if(cur == 0 || l > e || s > r) {
		return 0;
	}
	if(l <= s && e <= r) {
		return ygcd[cur];
	}
	ll ans = 0;
	if(l <= ykey[cur] && ykey[cur] <= r) {
		ans = gcd2(ans, yval[cur]);
	}
	ans = gcd2(ans, query_y(ylft[cur], l, r, s, ykey[cur] - 1));
	ans = gcd2(ans, query_y(yrgt[cur], l, r, ykey[cur] + 1, e));
	return ans;
}

void update_x(int cur, int s, int e, int x, int y, ll v) {
	if(s == e) {
		xseg[cur] = update_y(xseg[cur], y, v);
		return;
	}
	int m = s + (e - s) / 2;
	if(x <= m) {
		if(xlft[cur] == 0) {
			xlft[cur] = new_x_node();
		}
		update_x(xlft[cur], s, m, x, y, v);
	} else {
		if(xrgt[cur] == 0) {
			xrgt[cur] = new_x_node();
		}
		update_x(xrgt[cur], m + 1, e, x, y, v);
	}
	ll left_val = query_y(xseg[xlft[cur]], y, y, 0, inner_count - 1);
	ll right_val = query_y(xseg[xrgt[cur]], y, y, 0, inner_count - 1);
	xseg[cur] = update_y(xseg[cur], y, gcd2(left_val, right_val));
}

ll query_x(int cur, int s, int e, int xl, int xr, int yl, int yr) {
	if(cur == 0 || xl > e || s > xr) {
		return 0;
	}
	if(xl <= s && e <= xr) {
		return query_y(xseg[cur], yl, yr, 0, inner_count - 1);
	}
	int m = s + (e - s) / 2;
	return gcd2(query_x(xlft[cur], s, m, xl, xr, yl, yr),
				query_x(xrgt[cur], m + 1, e, xl, xr, yl, yr));
}

void init(int R, int C) {
	row_count = R;
	col_count = C;
	swapped_axes = R > C;
	outer_count = swapped_axes ? C : R;
	inner_count = swapped_axes ? R : C;
	xlft.clear();
	xrgt.clear();
	xseg.clear();
	ylft.clear();
	yrgt.clear();
	ykey.clear();
	yval.clear();
	ygcd.clear();
	xlft.push_back(0);
	xrgt.push_back(0);
	xseg.push_back(0);
	ylft.push_back(0);
	yrgt.push_back(0);
	ykey.push_back(0);
	yval.push_back(0);
	ygcd.push_back(0);
	root = new_x_node();
}

void update(int P, int Q, long long K) {
	if(swapped_axes) {
		update_x(root, 0, outer_count - 1, Q, P, K);
	} else {
		update_x(root, 0, outer_count - 1, P, Q, K);
	}
}

long long calculate(int P, int Q, int U, int V) {
	if(swapped_axes) {
		return query_x(root, 0, outer_count - 1, Q, V, P, U);
	}
	return query_x(root, 0, outer_count - 1, P, U, Q, V);
}
