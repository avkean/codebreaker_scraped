#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define FOR(i, a, b) for(ll i = (ll)(a); i <= (ll)(b); i++)
#define DEC(i, a, b) for(ll i = (ll)(a); i >= (ll)(b); i--)
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<ll, pi> ipi;
typedef pair<pi, pi> pipi;
#define mp make_pair
#define f first
#define s second
typedef vector<ll> vi;
typedef vector<pi> vpi;
typedef vector<pii> vpii;
#define pb push_back
#define pf push_front
#define all(v) v.begin(), v.end()
#define size(v) (ll) v.size()
#define disc(v) sort(all(v)); v.resize(unique(all(v)) - v.begin());
#define memset(x, v) memset(x, v, sizeof x)
#define INF (const ll) (1e9 + 100)
#define LLINF (const ll) 1e18
#define mod (const ll) 998244353
#define fastio ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define sandybridge __attribute__((optimize("Ofast"), target("arch=sandybridge")))
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());    //can be used by calling rng() or shuffle(A, A+n, rng)
inline ll rand(ll x, ll y) { ++y; return (rng() % (y-x)) + x; } //inclusive

// https://tlx.toki.id/contests/troc-24/editorial

ll t, n, m, fac[200005], inv[200005];

ll qexp(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1) res = (res * a) % mod;
		a = (a * a) % mod;
		b >>= 1;
	}
	return res;
}

inline ll choose(ll n, ll k) {
	if (!(n >= k and k >= 0)) return 0;
	return (fac[n] * inv[k] % mod) * inv[n-k] % mod;
}

int main() {
	fac[0] = 1, inv[0] = 1;
	FOR(i, 1, 200000) fac[i] = (fac[i-1] * i) % mod, inv[i] = qexp(fac[i], mod-2);
	
	fastio; cin >> t;
	while (t--) {
		cin >> n >> m;
		cout << (n == 3 ? m-2 : (choose(m, n) - choose(m-n+1, n) - (n & 1 ? 2ll*choose(m-n, n/2) : choose(m-n-1, n/2-1)+choose(m-n+1, n/2)) + 3ll*mod) % mod) << "\n";
	}
}
