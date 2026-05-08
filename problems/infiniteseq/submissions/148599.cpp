#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;
int memo[1000005];
const int mod = 1e9 + 7;

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n;
	//cout << dp(n) << '\n';
	memo[0] = 1;
	memo[1] = n;
	int pre = 1;
	memo[2] = (n * n)%mod;
	for(int i=3;i<=n;i++){
		memo[i] = memo[i-1] + pre + (n-1) * (n-1) + (n+1-i);
		memo[i] %= mod;
		pre += memo[i-2];
		pre %= mod;
	}
	cout << memo[n];
}
