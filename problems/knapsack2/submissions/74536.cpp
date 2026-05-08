#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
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

// kinda blackbox oof, refer to editorial/errorgorn's first code

const ll buf = 5000; // buffer = max weight of element
ll n, c, arr[5005], dp[5005][10005];

int main() {
	fastio; cin >> n >> c;
	FOR(i, 1, n) cin >> arr[i];
	
	ll cur = 0, b = -1;
	FOR(i, 1, n) {
		if (cur + arr[i] >= c) {
			b = i;
			break;
		}
		cur += arr[i];
	}
	if (b == -1) return cout << -1, 0;
	
	// 0 = 0, 10000 = 2*buffer
	dp[b-1][buf + cur - c] = b;
	FOR(i, 0, buf-1) FOR(j, buf+1, 10000) dp[i][j] = 1;
	FOR(t, b, n) {
		FOR(m, 0, 10000) dp[t][m] = dp[t-1][m];
		FOR(m, 0, 10000) if (m + arr[t] <= 10000) dp[t][m+arr[t]] = max(dp[t][m+arr[t]], dp[t-1][m]);
		DEC(m, 10000, buf+1) DEC(j, dp[t][m]-1, dp[t-1][m]) dp[t][m-arr[j]] = max(dp[t][m-arr[j]], j);
	}
	if (dp[n][buf] == 0) return cout << -1, 0;
	
	set<ll> s; FOR(i, 1, b-1) s.insert(i);
	c = buf;
	DEC(i, n, b) {
		while (true) {
			if (dp[i][c] == dp[i-1][c]) break;
			else if (c >= arr[i] and dp[i-1][c-arr[i]] == dp[i][c]) {
				s.insert(i);
				c -= arr[i];
				break;
			}
			s.erase(dp[i][c]);
			c += arr[dp[i][c]];
		}
	}
	cout << size(s) << "\n";
	for (auto it:s) cout << it << " ";
}
