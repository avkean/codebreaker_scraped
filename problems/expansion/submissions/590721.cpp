#include <bits/stdc++.h>
using namespace std;

			
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

	long long t;cin >> t;
	while(t--){
		long long n,l;cin >> n >> l;
		vector<pair<long long,long long>> v(n);
		for(int i = 0;i<n;i++){
			long long x,c;cin >> x >> c;
			//v[i] = {max(1LL,x-c),min(l,x+c)};
			v[i] = {x,c};
		}
		//sort(v.begin(),v.end());
		vector<long long> dp(l+1,LLONG_MAX);
		
		//dp[v[0].first-1] = v[0].first - 1;// let dp[i] be min number of pumps to cover from 1 to i
		dp[0] = 0;
		 
		for(int j = 1;j<=l;j++){
			dp[j] = min(dp[j], dp[j-1] + 1);

			for(int i = 0;i<n;i++){
				long long left = v[i].first;
				long long right = v[i].second;
				long long count = max(0LL, abs(j - left) - right);
				long long prev = max(0LL, left - max(right,abs(j - left)) -1);
				dp[j] = min(dp[j], dp[prev] + count);
				//if (dp[max(left-(j-right)-1,0LL)] != LLONG_MAX && max(left - (j-right) - 1,0LL)>= 0 && left-(j-right)-1 <= l){
		
					//dp[j] = min(dp[j],j - right + dp[max(left-(j-right)-1,0LL)]);
				//}

			}
					
		}
		//long long extra = v[0].first - 1;
		//if (dp[l] == LLONG_MAX){
			//cout << extra << '\n';
			
		//}
		//else{
			//cout << dp[l]<< '\n';
		//}
		cout << dp[l] << '\n';
	}

}