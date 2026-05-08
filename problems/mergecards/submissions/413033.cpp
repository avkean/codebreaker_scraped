#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios::sync_with_stdio(0);cin.tie(0);
	int t;
	cin >> t;
	while(t--){
		int n;
		cin >> n;
		long long arr[n],pref[n+1];
		pref[0]=0;
		for(int i=0; i<n; i++) cin >> arr[i],pref[i+1]=pref[i]+arr[i];
		long double dp[n][n],st[n],en[n];
		for(int i=0; i<n; i++) dp[i][i]=st[i]=en[i]=0;
		for(int i=1; i<n; i++){
			for(int j=0; j<n-i; j++){
				dp[j][j+i]=(long double)(st[j]+en[j+i])/i+pref[j+i+1]-pref[j];
				st[j]+=dp[j][j+i];
				en[j+i]+=dp[j][j+i];
			}
		}
		cout << fixed << setprecision(10) << dp[0][n-1] << '\n';
	}
}
