#include <bits/stdc++.h>
using namespace std;
#define int long long
#define f first
#define s second

const int mod=1'000'000'007;
signed main(){
	int n;cin>>n;
	vector<int> v(n+1), dp(n+1, 0), ps(n+1, 0);
	for (int i=1;i<=n;i++){
		cin>>v[i];
	}
	vector<pair<int,int>> s={{0, 0}}; // {index, sum};
	int last=0;
	for(int i=1;i<=n;i++){
		while(v[s.back().f] > v[i]){
			s.pop_back();
		}
		dp[i]=(s.back().s + ps[i-1] - ps[s.back().f] + (s.back().f == 0 ? 1 : 0)) % mod;
		last=s.back().s;
		ps[i]=(ps[i-1] + dp[i])%mod;
		s.push_back({i, (s.back().s + dp[i])%mod});
		//printf("i %lld, dp %lld\n", i, dp[i]);
	}
	int ans=(dp[n] + last)%mod;
	while(ans < 0) ans += mod;
	cout<<ans;
}
