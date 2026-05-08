
// he refreshes my soul. He guides me along the right
// paths for his name's sake
// Psalms 23:3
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
#define MAXN 1000005

int n, q, MOD, s;
ll a[MAXN];
bool isd[MAXN];
vi p;
ll pprod[MAXN];
int pwsm[MAXN][15];
ll pcpw[15][MAXN];

ll fpow(ll b, ll p) {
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

int gcd(ll a, ll b, ll &x, ll &y) {
	pll pa = MP(1, 0), pb = MP(0, 1);
	while (b) {
		ll d = a / b;
		a -= d * b;
		pa.FI -= pb.FI * d;
		pa.SE -= pb.SE * d;
		swap(a, b);
		swap(pa, pb);
	}
	x = pa.FI, y = pa.SE;
	return a;
}
inline int gcd(ll a, ll b) {
	ll x, y;
	return gcd(a, b, x, y);
}

inline ll inv(ll a) {
	ll x, y;
	//assert(gcd(a, MOD, x, y) == 1);
	//assert(a * x + MOD * y == 1);
	gcd(a, MOD, x, y);
	return (x % MOD + MOD) % MOD;
}

int main() {
	scanf("%d%d%d%d", &n, &q, &MOD, &s);
	mt19937 rnd(s);
	REP (i, 1, n + 1) {
		scanf("%lld", &a[i]);
		if (a[i] < 0) {
			a[i] = -a[i];
			isd[i] = 1;
		}
	}
	int m = MOD;
	for (int i = 2; i * i <= m; i++) {
		if (m % i == 0) {
			while (m % i == 0) {
				m /= i;
			}
			debug("%d\n", i);
			p.pb(i);
		}
	}
	if (m != 1) {
		debug("%d\n", m);
		p.pb(m);
	}
	REP (i, 0, p.size()) {
		pcpw[i][0] = 1;
		REP (j, 1, MAXN) {
			pcpw[i][j] = pcpw[i][j - 1] * p[i] % MOD;
		}
	}
	pprod[0] = 1;
	REP (i, 1, n + 1) {
		REP (j, 0, p.size()) {
			int cnt = 0;
			while (a[i] % p[j] == 0) {
				a[i] /= p[j];
				cnt++;
			}
			if (isd[i]) {
				pwsm[i][j] = -cnt;
			} else {
				pwsm[i][j] = cnt;
			}
			pwsm[i][j] += pwsm[i - 1][j];
		}
		if (isd[i]) {
			pprod[i] = pprod[i - 1] * inv(a[i]) % MOD;
		} else {
			pprod[i] = pprod[i - 1] * a[i] % MOD;
		}
		debug("%d: %lld\n", i, pprod[i]);
	}
	while (q--) {
		int l = rnd() % n + 1, r = rnd() % n + 1;
		if (l > r) swap(l, r);
		debug("%d %d\n", l, r);
		ll ans = pprod[r] * inv(pprod[l - 1]) % MOD;
		REP (i, 0, p.size()) {
			int pw = pwsm[r][i] - pwsm[l - 1][i];
			if (pw < 0) {
				ans = -1;
				break;
			} else {
				ans = ans * (pw < MAXN ? pcpw[i][pw] : fpow(p[i], pw)) % MOD;
			}
		}
		printf("%lld\n", ans);
	}
	return 0;
}
