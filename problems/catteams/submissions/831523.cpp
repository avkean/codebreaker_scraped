// oops i thought it was d&c
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

i64 dp[2][2][1000][20000];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

	int n, k;
	cin >> n >> k;
	vector<i64> v(n);
	for (int i = 0; i < n; i++){
		cin >> v[i];
	}
	for (int i = 0; i < k; i++){
		if (i){
			for (int j = 0; j < n; j++){
				dp[0][0][i][j] = !j ? -100000000ll : dp[1][1][i - 1][j - 1];
			}
		}
		else{
			for (int j = 0; j < n; j++){
				dp[0][0][i][j] = 0;
			}
		}
		for (int j = 0; j < n; j++){
			dp[1][1][i][j] = max(dp[0][0][i][j], !j ? -100000000ll : max({dp[0][1][i][j - 1] - v[j], dp[1][0][i][j - 1] + v[j], dp[1][1][i][j - 1]}));
			dp[1][0][i][j] = max(dp[0][0][i][j] - v[j], !j ? -100000000ll : dp[1][0][i][j - 1]);
			dp[0][1][i][j] = max(dp[0][0][i][j] + v[j], !j ? -100000000ll : dp[0][1][i][j - 1]);
		}
	}
	//cout << dp.back().back().back().back() << '\n'; :(
	cout << dp[1][1][k - 1][n - 1] << '\n';
}

