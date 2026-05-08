#include <bits/stdc++.h>
using namespace std;
const int MAXN = 10005;
const int inf = 1e9 + 7;
int nums, worth, tvec[MAXN], vvec[MAXN], overall[2 * MAXN], dp[2][2 * MAXN][2], ret[2 * MAXN][2]; // bal, taking child
void calc(int start, int ind){
	bool bind = 0;
	for (int bal = 0; bal <= 2 * nums; bal++){
		dp[bind][bal][0] = overall[bal];
		dp[bind][bal][1] = -inf;
	}
	int i = start;
	do{
		bind = !bind;
		for (int bal = 0; bal <= 2 * nums; bal++){
			dp[bind][bal][0] = dp[!bind][bal][1];
			if (bal >= 1) dp[bind][bal][0] = max(dp[bind][bal][0], dp[!bind][bal - 1][0]);
			if (bal + worth <= 2 * nums) dp[bind][bal][0] = max(dp[bind][bal][0], dp[!bind][bal + worth][0] + vvec[i]);
			dp[bind][bal][1] = dp[!bind][bal][0] + vvec[i];
		}
		i = tvec[i];
	} while (i != start);
	for (int bal = 0; bal <= 2 * nums; bal++) ret[bal][ind] = dp[bind][bal][0];
}
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> nums >> worth;
	for (int i = 0; i < nums; i++) cin >> tvec[i] >> vvec[i];
	for (int i = 0; i <= 2 * nums; i++) overall[i] = -inf;
	overall[nums] = 0;
	vector<bool> pro(nums, 0);
	for (int i = 0; i < nums; i++){
		if (pro[i]) continue;
		calc(i, 0); calc(tvec[i], 1);
		for (int i = 0; i <= 2 * nums; i++) overall[i] = max(ret[i][0], ret[i][1]);
		int x = i;
		do{
			pro[x] = 1;
			x = tvec[x];
		} while (x != i);
	}
	int ans = 0;
	for (int i = nums; i <= 2 * nums; i++) ans = max(ans, overall[i]);
	cout << ans;
}