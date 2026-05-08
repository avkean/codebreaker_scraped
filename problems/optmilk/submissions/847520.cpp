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
const int N = 4e4+5;
vi a(N);

struct node {
	int s,e,m;
	int dp[2][2];
	node *l=nullptr, *r=nullptr;
	node (int _s, int  _e){
		s = _s, e = _e, m = (s + e) >> 1;
		if(s != e){
			l = new node(s, m);
			r = new node(m +1, e);
			rep(i,0,1) rep(j,0,1) {
				dp[i][j]=max({l->dp[i][0] + r->dp[0][j],
				l->dp[i][1] + r->dp[0][j],
				l->dp[i][0] + r->dp[1][j]});
			}	
		} else {
			dp[0][0]=0LL;
			dp[1][1]=a[s];
			dp[0][1]=dp[1][0]=LLONG_MIN;
		}
	}
	
	void upd(int p, int v){
		if (s == e){
			dp[1][1] = v;
		} else {
			if (p <= m) l->upd(p, v);
			else r->upd(p, v);
			rep(i,0,1) rep(j,0,1) {
				dp[i][j]=max({l->dp[i][0] + r->dp[0][j],
				l->dp[i][1] + r->dp[0][j],
				l->dp[i][0] + r->dp[1][j]});
			}
		}
	}	
};

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,d,ans=0;
    cin >> n >> d;
    rep(i,1,n) cin>>a[i];
    node *root = new node(1,n);
    while(d--) {
		int i,m;
		cin>>i>>m;
		root->upd(i,m);
		ans+=max({root->dp[0][0],root->dp[0][1],
			root->dp[1][0],root->dp[1][1]});
	}
	cout << ans << "\n";
    return 0;
}



