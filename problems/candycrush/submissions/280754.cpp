#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int n, c, p;
int memo[405][405][405], R[405][405], L[405][405], db[405][405], val[405][405];
char G[405][405];

int dp(int l, int r, int x){
	if(l == 1 && r == n)return (p - x) * val[1][n];
	if(memo[l][r][x] != -1)return memo[l][r][x];
	int ans = (p - x) * val[l][r];
	if(x > n)return memo[l][r][x] = ans;
	if(db[l][r])ans = max(ans, dp(max(1ll, l - 1), min(n, r + 1), x + 1) + db[l][r]);
	if(R[l][r])ans = max(ans, dp(l, min(n, r + 1), x + 1) + R[l][r]);
	if(L[l][r])ans = max(ans, dp(max(1ll, l - 1), r, x + 1) + L[l][r]);
	return memo[l][r][x] = ans;
}

void solve(){
	cin >> n >> c >> p;
	for(int i = 1; i <= n; i++){
		for(int j = 1; j <= n; j++)cin >> G[i][j];
	}
	for(int i = 1; i <= n; i++){
		int lft = 0;
		char pp = '0';
		int cur = 0;
		for(int j = 1; j <= n; j++){
			if(pp == G[j][i])cur++;
			else cur = 1;
			pp = G[j][i];
			if(cur >= 3){
				lft = max(lft, cur * cur);
				R[i][i] = max(R[i][i], cur * cur);
				L[i][i] = max(L[i][i], cur * cur);
				val[i][i] = max(val[i][i], cur * cur);
				db[i][i] = max(db[i][i], cur * cur);
			}
		}
		for(int j = i; j <= n; j++){
			char prv = '0';
			int cnt = 0;
			for(int k = 1; k <= n; k++){
				if(prv == G[k][j])cnt++;
				else cnt = 1;
				prv = G[k][j];
				if(cnt >= 3)val[i][j] = max(val[i][j], cnt * cnt);
			}
			R[i][j] = max(R[i][j], val[i][j]);
			L[i][j] = lft;
		}
	}
	for(int i = 1; i <= n; i++){
		char prv = '0';
		int cur = 0;
		for(int j = 1; j <= n; j++){
			if(prv == G[i][j])cur++;
			else cur = 1;
			prv = G[i][j];
			if(cur < 3)continue;
			int lf = j - cur + 1;
			db[lf][j] = cur * cur;
			for(int k = lf; k <= j; k++){
				if(k <= j - 2){
					R[k][j] = max(R[k][j], (j - k + 1) * (j - k + 1));
					val[k][j] = max(val[k][j], (j - k + 1) * (j - k + 1));
					db[k][j] = (j - k + 1) * (j - k + 1);
					L[k][j] = max(L[k][j], (j - k + 1) * (j - k + 1));
				}
			}
		}
	}
	for(int i = 1; i <= n; i++){
		for(int j = 1; j <= n - i + 1; j++){
			for(int k = j + i; k <= n; k++) val[j][k] = max(val[j][k], val[j][k-1]);
			for(int k = j - 1; k >= 1; k--) val[k][j + i - 1] = max(val[k][j + i - 1], val[k+1][j + i - 1]);
		}
	}
	for(int i = n; i >= 1; i--){
		for(int j = i - 1; j >= 1; j--)R[j][i] = max(R[j][i], R[j+1][i]);
	}
	for(int i = 1; i <= n; i++){
		for(int j = i + 1; j <= n; j++)L[i][j] = max(L[i][j], L[i][j-1]);
	}
	memset(memo, -1, sizeof(memo));
	/*
	for(int i = 1; i <= n; i++){
		for(int j = i; j <= n; j++){
			cout << val[i][j] << ' ';
		}
		cout << '\n';
	}
	for(int i = 1; i <= n; i++){
		for(int j = i; j <= n; j++){
			cout << db[i][j] << ' ';
		}
		cout << '\n';
	}
	for(int i = 1; i <= n; i++){
		for(int j = i; j <= n; j++){
			cout << L[i][j] << ' ';
		}
		cout << '\n';
	}
	for(int i = 1; i <= n; i++){
		for(int j = i; j <= n; j++){
			cout << R[i][j] << ' ';
		}
		cout << '\n';
	}
	*/
	cout << dp(c, c, 0) << '\n';
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
