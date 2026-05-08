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

struct Fenwick {
    int n;
    vll bit;

    Fenwick(int size) : n(size), bit(size + 1) {}

    // Point update for a single BIT
    void update(int i, ll val) {
		i++;
        while (i <= n) {
            bit[i] += val;
            i += i & -i;
        }
    }

    // Prefix sum query on a single BIT
    ll query(int i) {
		i++;
        ll res = 0;
        while (i > 0) {
            res += bit[i];
            i -= i & -i;
        }
        return res;
    }
};

int main() {
    int n;
	cin>>n;
	vi a(n), b(n), c(n);
	vi ra(n), rb(n), rc(n);
	REP(i, n) {
		cin>>a[i];
		a[i]--;
		ra[a[i]] = i;
	}
	REP(i, n) {
		cin>>b[i];
		b[i]--;
		rb[b[i]] = i;
	}
	REP(i, n) {
		cin>>c[i];
		c[i]--;
		rc[c[i]] = i;
	}
	ll ans = 0;
    Fenwick tree = Fenwick(n);
	RREP(i, n) {
		int r = ra[b[i]];
		ans += tree.query(r-1);
		tree.update(r, 1);
	}
	tree = Fenwick(n);
	RREP(i, n) {
		int r = rb[c[i]];
		ans += tree.query(r-1);
		tree.update(r, 1);
	}
	tree = Fenwick(n);
	RREP(i, n) {
		int r = rc[a[i]];
		ans += tree.query(r-1);
		tree.update(r, 1);
	}
	cout<<(1LL * n * (n-1) - ans) / 2;
}
