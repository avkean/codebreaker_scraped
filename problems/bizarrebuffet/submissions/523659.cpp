#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
	int n;
	std::cin >> n;
	std::vector <int> arr(n+1, 0), pneg(n+1, -LLONG_MAX/2), ppos(n+1, -LLONG_MAX/2), dp(n+1, 0);
	
	for(int i=1; i<=n; i++){
		std::cin >> arr[i];
	}
	
	
	for(int i=1; i<=n; i++){
		pneg[i]=max(pneg[i-1], dp[i-1]-arr[i]);
		ppos[i]=max(ppos[i-1], dp[i-1]+arr[i]);
		//std::cout << pneg[i] << " " << ppos[i] << "\n";
		dp[i]=max(pneg[i]+arr[i], ppos[i]-arr[i]);
	}
	
	std::cout << dp[n];
}
