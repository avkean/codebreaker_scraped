#include <bits/stdc++.h>
using namespace std;
using lli = long long;
const int MOD = 1e9 + 7;

inline constexpr void ADD(int &x, int y) {
	x += y;
	while (x >= MOD)
		x -= MOD;
}

inline constexpr int CEIL_DIV(int x, int y) {
	return (x + y - 1) / y;
}

const int MAX = 300 + 7, MAX_VAL = 2000, MAX_N = 1e6 + 2;
int R, C, N, grid[MAX][MAX], pos[MAX_N];
vector<int> vals;

void input() {
	cin >> R >> C >> N;
	for (int i = 1; i <= R; i++)
	for (int j = 1; j <= C; j++)
		cin >> grid[i][j];

	for (int d = N; d >= 1; d--)
		vals.push_back(CEIL_DIV(N, d));
	vals.resize(unique(vals.begin(), vals.end()) - vals.begin());

	memset(pos, -1, sizeof pos);
	for (int p = 0; p < int(vals.size()); p++)
		pos[vals[p]] = p;
}

int dp[2][MAX][MAX_VAL];

void solve() {
	memset(dp, 0, sizeof dp);
	dp[1][1][pos[CEIL_DIV(N, grid[1][1])]] = 1;

	for (int i = 1; i <= R; i++) {
		int NEW = (i ^ 1) & 1, OLD = i & 1;
		memset(dp[NEW], 0, sizeof dp[NEW]);

		for (int j = 1; j <= C; j++) 
		for (int v : vals) {
			if (j < C)
				ADD(dp[OLD][j + 1][pos[CEIL_DIV(v, grid[i][j + 1])]], dp[OLD][j][pos[v]]);
			if (i < R) 
				ADD(dp[NEW][j][pos[CEIL_DIV(v, grid[i + 1][j])]], dp[OLD][j][pos[v]]);
		}
	}

	cout << dp[R & 1][C][pos[1]];
}
	
int main(void) {
	ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);

	input();
	solve();

	return 0;
}
