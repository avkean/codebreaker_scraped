#include <bits/stdc++.h> 
using namespace std;

template <class T>
inline bool mnto(T& a, T b) {return a > b ? a = b, 1 : 0;}
template <class T>
inline bool mxto(T& a, T b) {return a < b ? a = b, 1: 0;}
#define REP(i, s, e) for (int i = s; i < e; i++)
#define RREP(i, s, e) for (int i = s; i >= e; i--)
typedef long long ll;
typedef long double ld;
#define MP make_pair
#define FI first
#define SE second
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
#define MT make_tuple
typedef tuple<int, int, int> iii;
#define ALL(_a) _a.begin(), _a.end()
#define pb push_back
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;

#ifdef DEBUG
#define debug(args...) printf(args)
#else
#define debug(args...)
#endif

#define INF 1000000005
#define LINF 1000000000000000005
#define MOD 998244353
#define MAXN 300005
#define MAXAL 30
#define MAXNL 19

struct basis {
	int b[MAXAL], t[MAXAL];
	basis() {
		REP (i, 0, MAXAL) {
			b[i] = 0;
			t[i] = -1;
		}
	}
	void insert(int x, int curt) {
		while (x) {
			int i = 31 - __builtin_clz(x & (-x));
			if (b[i] != 0) {
				if (t[i] < curt) {
					swap(t[i], curt);
					swap(b[i], x);
				}
				x ^= b[i];
			} else {
				b[i] = x;
				t[i] = curt;
				return;
			}
		}
	}
} bs;

int n, q;
int a[MAXN];
int ans[MAXN];

struct qt {
	int l, r, i;
} lr[MAXN];

int fpow(ll b, int p) {
	ll res = 1;
	while (p) {
		if (p & 1) {
			res = res * b % MOD;
		}
		b = b * b % MOD;
		p >>= 1;
	}
	return res;
}

int main() {
	scanf("%d%d", &n, &q);
	REP (i, 1, n + 1) {
		scanf("%d", &a[i]);
	}
	REP (i, 0, q) {
		scanf("%d%d", &lr[i].l, &lr[i].r);
		lr[i].i = i;
	}
	sort(lr, lr + q, [&] (qt l, qt r) {
			if (l.r == r.r) return l.l < r.l;
			return l.r < r.r;
			});
	int r = 0;
	REP (i, 0, q) {
		while (r < lr[i].r) {
			r++;
			bs.insert(a[r], r);
		}
		int sze = 0;
		REP (j, 0, MAXAL) {
			if (bs.t[j] >= lr[i].l) {
				sze++;
			}
		}
		ans[lr[i].i] = fpow(2, lr[i].r - lr[i].l + 1 - sze);
	}
	REP (i, 0, q) {
		printf("%d\n", ans[i]);
	}
	return 0;
}
