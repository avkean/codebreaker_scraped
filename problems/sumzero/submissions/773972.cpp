#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
vector<vi> idx(20, vi(400005, -1));
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin>>n;
    vi pre(n+5, 0);
    int val = 0;
    rep(i, 1, n) {
		int c;cin>>c;
		val+=c;
		pre[i] = val;
	}
	map<int, int> m;
	m[0] = 0; 
	rep(i,1,n) {
		auto it = m.find(pre[i]);
		idx[0][i] = idx[0][i-1];
		if(it!=m.end()) {
			idx[0][i] = max(idx[0][i], (*it).se);
		} 
		m[pre[i]] = i;
	}
	rep(i,1,19) {
		rep(j,1,n) {
		  if(idx[i-1][j]!=-1) idx[i][j] = idx[i-1][idx[i-1][j]];
		}
	}
	
	int q;cin>>q;
	while(q--) {
		int l,r;
		cin>>l>>r;
		int res = 0;
		while(l<=r) {
			bool stop = 1;
			for(int i=19;i>=0;i--) {
				if(idx[i][r]>=l-1) {
					res+=1<<i;
					r = idx[i][r];
					stop = 0;
				} 
			}
			if(stop) break;
		}
		cout << res << "\n";
	}
    return 0;
}
