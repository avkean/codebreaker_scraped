#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>
const int N = 2000;
vector<vi> dp(N, vi(N, -1));
vi id[2];
vector<pii> p;

int deepee(int l, int r) {
	if(l>=r) return 0;
	if(dp[l][r]!= -1) return dp[l][r];
	
	dp[l][r] = deepee(l+1, r);
	int b = (p[l].se==1?0:1); 
	auto it = upper_bound(id[b].begin(), id[b].end(), l);
	while(it!=id[b].end() && *it <= r) {
		int x = *it;
		dp[l][r]=max(dp[l][r], deepee(l+1, x-1) + deepee(x+1, r) + p[x].fi-p[l].fi);
		it++;
	}
	return dp[l][r];
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m, pos;
    cin>>n>>m;

    rep(i,1,n) {
		cin>>pos;
		p.eb(pos,0);
	}
    rep(i,1,m) {
		cin>>pos;
		p.eb(pos,1);
	}
	sort(p.begin(), p.end());
    rep(i,0,m+n-1) id[p[i].se].pb(i);
   
    sort(p.begin(), p.end());
	cout << deepee(0,m+n-1) << "\n"; 
    return 0;
}



