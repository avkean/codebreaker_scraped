#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	
	int n,k; cin>>n>>k;
	int a[n], b[n];
	
	int gap = k;
	for(int i=0; i<n; i++) cin>>a[i];
	for(int i=0; i<n; i++) cin>>b[i];
	
	int sum = 0, ans = 1e18;
	for(int i=0; i<n; i++){
		gap -= a[i];
		sum += b[i];
		if(abs(gap) <= abs(sum)) ans = 0;
		else ans = min(ans, abs(gap)-abs(sum));
	}
	
	cout<<ans;
	
	return 0;
}