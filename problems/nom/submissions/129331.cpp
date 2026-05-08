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
#define ppb pop_back
#define eb emplace_back
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
using db = double;
using ll = long long;
using ld = long double;
using ii = pair<int, int>;
using iii = tuple<int, int, int>;
using iiii = tuple<int, int, int, int>;
template<class key, class value = null_type, class cmp = less<key> >
using ordered_set = tree<key, value, cmp, rb_tree_tag, tree_order_statistics_node_update>;

const int MOD = 1e9 + 7;
int N, M, ans, cnt[2005], fac[5005], inv_fac[5005], dp[2005][2005];

int exp_mod(int a, int b) {
	int r = 1;
	while (b) {
		if (b & 1ll) r = r * a % MOD;
		a = a * a % MOD;
		b >>= 1ll;
	}
	return r;
}

int npk(int n, int k) {
	if (k < 0 || k > n) return 0;
	return fac[n] * inv_fac[n - k] % MOD;
}

int nck(int n, int k) {
	if (k < 0 || k > n) return 0;
	return npk(n, k) * inv_fac[k] % MOD;
}

main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> N >> M;
	fac[0] = inv_fac[0] = 1;
	for (int i = 1; i <= 5000; i++) {
		fac[i] = fac[i - 1] * i % MOD;
		inv_fac[i] = exp_mod(fac[i], MOD - 2);
	}
	for (int i = 1; i <= 2 * N; i++) cnt[i % M + 1]++;
	dp[0][0] = 1;
	for (int i = 0; i <= N; i++)
		for (int j = 1; j <= M; j++)
			for (int k = 0; k <= i && 2 * k <= cnt[j]; k++)
				dp[i][j] = (dp[i][j] + dp[i - k][j - 1] * nck(i, k) % MOD * npk(cnt[j], 2 * k) % MOD) % MOD;
	// inclusion-exclusion principle
	for (int i = 1; i <= N; i++) { // let the set of violations have size = i
		ans = (ans + ((i & 1) ? 1 : -1) * nck(N, i) * dp[i][M] % MOD * fac[2 * N - 2 * i] % MOD) % MOD;
	}
	cout << ((fac[2 * N] - ans) % MOD + MOD) % MOD << '\n';
}
