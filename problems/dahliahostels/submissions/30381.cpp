#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
#define int long long
#define mp make_pair
#define mt make_tuple
#define pb push_back
#define pf push_front
#define ppb pop_back
#define ppf pop_front
#define eb emplace_back
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef double db;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> ii;
typedef tuple<int, int, int> iii;
typedef tuple<int, int, int, int> iiii;
typedef tree<ii, null_type, less<ii>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;

int ans, N, K, C, dp[10000005][2];
const int MOD = 998244353;

main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> N >> K >> C;
	K = min(N, K);
	for (int i = 1; i <= K; i++) dp[i][0] = 1;
	for (int i = 1, prf0 = 0, prf1 = 0; i <= N; i++) {
		if (i >= K + 1) prf0 -= dp[i - (K + 1)][0], prf1 -= dp[i - (K + 1)][1];
		prf0 %= MOD;
		prf1 %= MOD;
		dp[i][0] += prf1 + (C - 2) * prf0 % MOD;
		dp[i][1] += (C - 1) * prf0 % MOD;
		dp[i][0] %= MOD;
		dp[i][1] %= MOD;
		prf0 += dp[i][0];
		prf0 %= MOD;
		prf1 += dp[i][1];
		prf1 %= MOD;
	}
	for (int i = 1; i <= K; i++) {
		ans += i * (dp[N - i][0] * (C * (C - 1) % MOD) % MOD) % MOD;
		ans %= MOD;
	}
	if (ans < 0) ans += MOD;
	cout << ans << '\n';
}
