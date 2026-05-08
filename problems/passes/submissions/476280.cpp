#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll dp[1<<15];
main() {
	string s; cin >> s;
	int N = s.size();
	vector<int> v[15];
	for(int i=0;i<N;i++) v[s[i]-65].push_back(i);
	vector<ll> sth[15][15];
	for(int i=0;i<15;i++) for(int j=0;j<15;j++) sth[i][j].push_back(0);
	for(int i=0;i<15;i++) for(int j=0;j<15;j++) for(auto k: v[i]) sth[i][j].push_back(lower_bound(v[j].begin(),v[j].end(),k)-v[j].begin()+(sth[i][j].size()?sth[i][j].back():0));
	fill(dp,dp+(1<<15),2e14);
	dp[0] = 0;
	for(int i=1;i<(1<<15);i++) for(int j=0;j<15;j++) if(i&(1<<j)) {
		int l = -1, h = v[j].size();
		while(h-l>1) {
			int m = (l+h)>>1;
			int cst = v[j].size()-1-(m<<1);
			for(int k=0;k<15;k++) if((j!=k)&&(i&(1<<k))) cst += (int(v[k].size())-((lower_bound(v[k].begin(),v[k].end(),v[j][m])-v[k].begin())<<1))<<1;
			if(cst>0) l=m;
			else h=m;
		}
		ll cst = (l*(l+1LL)+(ll(v[j].size())-l-1)*(ll(v[j].size())-l-2))>>1;
		for(int k=0;k<15;k++) if((j!=k)&&(i&(1<<k))) cst += (ll(v[k].size())*(v[j].size()-h)-sth[j][k].back()+(sth[j][k][h]<<1))<<1;
		dp[i]=min(dp[i],dp[i&(~(1<<j))]+cst);
	}
	cout << (dp[(1<<15)-1]>>1); if(dp[(1<<15)-1]&1) cout<<".5";
}
// complexity is O(2^G G^2 log N + N G log N)