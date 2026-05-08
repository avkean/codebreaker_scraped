#include <bits/stdc++.h>

#pragma GCC optimize("O3")

using namespace std;

using ll = long long;

#define int ll

using ii = pair<int, int>;
using iii = pair<ii, int>;

constexpr int INF = 1e18 + 5;
constexpr int MAXN = 200'000 + 5;
constexpr int MOD = 1e9 + 7;

int dp[10][MAXN];

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

	for (int i = 0; i < 10; ++i) dp[i][0] = 1;

	for (int i = 1; i < MAXN; ++i) {
		for (int j = 0; j < 9; ++j) dp[j][i] = dp[j+1][i-1];
		
		dp[9][i] = (dp[1][i-1] + dp[0][i-1]) % MOD;
	}
	
	int T; cin >> T;
	while (T--) {
		int N, M; cin >> N >> M;
		int tot = 0;
		while (N) {
			tot = (tot + dp[N%10][M]) % MOD;
			N /= 10;
		}
		
		cout << tot << '\n';
	}
}
