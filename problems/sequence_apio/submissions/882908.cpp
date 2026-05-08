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

typedef long double ld;

const ll INF = 1e15;
const ld eps = 1e-10;

struct Line {
    ll m, b;
	int p;
    ld xLeft;
    pair<ll, int> eval(ll x) const {
        return mp(m * x + b, p);
    }
};

struct ConvexHullTrick {
    vector<Line> lines;
	int ptr = 0;

    ld intersectX(const Line &l1, const Line &l2) {
        return (ld)(l1.b - l2.b) / (ld)(l2.m - l1.m);
    }

    void addLine(ll m, ll b, int p) {
        Line newL {m, b, p, 0.0L};
        while (!lines.empty()) {
            Line &l = lines.back();
            if (l.m == newL.m) {
                if (l.b > newL.b) {
					return;
				}
				lines.popb();
            } else {
                ld x = intersectX(l, newL);
                if (x <= l.xLeft) {
                	lines.popb();
				}
                else break;
            }
        }

        newL.xLeft = lines.empty() ? -1e30L : intersectX(lines.back(), newL);
        lines.pushb(newL);
    }

	pair<ll, int> query(ll x) {
	    // Move pointer forward while next line is better
	    while (ptr + 1 < (int)lines.size() && lines[ptr + 1].xLeft <= x) ptr++;
	    return lines[ptr].eval(x);
	}
};


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, k;
	cin>>n>>k;
	vll pref(n + 1);
	REP(i, n) {
		cin >> pref[i + 1];
		pref[i + 1] += pref[i];
	}
	vll pre(n + 1, 0), cur(n + 1, -INF);
	vvi pv(k + 1, vi(n + 1, -1));
	REP(cut, 1, k + 1) {
		fill(all(cur), -INF);
		ConvexHullTrick hull;
		for (int i = cut + 1; i <= n; i++) {
			int p = i - 1;
			hull.addLine(
				pref[p], pre[p] - pref[p] * pref[p], p
			);
			auto [res, pos] = hull.query(pref[i]);
			cur[i] = res;
			pv[cut][i] = pos;
		}
		swap(pre, cur);
	}
	cout << pre[n] << '\n';
	vi ans;
	int pos = n;
	RREP(cut, 1, k + 1) {
		cout<<pv[cut][pos]<<' ';
		pos = pv[cut][pos];
	}
	cout << '\n';
}