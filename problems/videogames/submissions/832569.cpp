#include<bits/stdc++.h>
#include<cassert>
using namespace std;
#define int long long
#define REP(i, a, b) for (int i = a; i < (int)b; i++)

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int n,k; cin>>n>>k;
    int enjoyment[n+1];
    int epsum[n+1];
    epsum[0] = 0;
    int pain[n+1];
    int totals[n+1];
    REP(i,1,n+1) {
		cin>>enjoyment[i];
		epsum[i] = epsum[i-1] + enjoyment[i];
	}
	REP(i,1,n+1) {
		cin>>pain[i];
		totals[i] = pain[i] + enjoyment[i];
	}
	map<int,int> mp;
	mp[0] = 0;
	bool exists = false;
	int ans = LLONG_MIN;
	int psum = 0;
	REP(i,1,n+1) {
		psum += totals[i];
		if (mp.find(psum-k) != mp.end()) {
			exists = true;
			ans = max(ans, epsum[i] - mp[psum-k]);
		}
		if (mp.find(psum) == mp.end()) mp[psum] = epsum[i];
		else mp[psum] = min(mp[psum],epsum[i]); 
		
	}
	if (!exists) cout<<"NO";
	else cout<<ans;
	
}