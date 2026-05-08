#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define FOR(i, a, b) for(ll i = (ll)a; i <= (ll)b; i++)
#define DEC(i, a, b) for(ll i = (ll)a; i >= (ll)b; i--)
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
#define mod (const ll) (1e9 + 7)
#define fastio ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define sandybridge __attribute__((optimize("Ofast"), target("arch=sandybridge")))
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());    //can be used by calling rng() or shuffle(A, A+n, rng)
inline ll rand(ll x, ll y) { ++y; return (rng() % (y-x)) + x; } //inclusive

ull n, t, a, b, m;

ull qexp(ull a, ull b, ull m) {
	ull res = 1;
	bool flag = 0;
	while (b) {
		if (b & 1) {
			if (res * a >= m) flag = 1;
			res = (res * a) % m;
		}
		if (a * a >= m and b != 1) flag = 1;
		a = (a * a) % m;
		b >>= 1;
	}
	return res + (flag ? m : 0);
}

ull totient(ull n) {
	ull res = n;
	for (ull i = 2; i*i <= n; i++) {
		if (n % i == 0) {
			res = res / i * (i-1);
			while (n % i == 0) n /= i;
		}
	}
	if (n > 1) res = res / n * (n-1);
	return res;
}

ull tetra(ull a, ull b, ull m) {
	if (m == 1) return 1;
	else if (b == 0) return 1;
	else if (b == 1) return (a >= m ? (a % m + m) : a % m);
	else if (a == 0) return (b & 1 ? 0 : 1);
	else if (a == 1) return 1;
	else return qexp(a, tetra(a, b-1, totient(m)), m);
}

int main() {
	fastio; cin >> n;
	FOR(i, 1, n) {
		cin >> t >> a >> b >> m;
		if (t == 1) cout << (a + b) % m;
		else if (t == 2) cout << (a * b) % m;
		else if (t == 3) cout << qexp(a, b, m) % m;
		else cout << tetra(a, b, m) % m;
		cout << "\n";
	}
}
