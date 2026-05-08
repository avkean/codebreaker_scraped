//Segment Tree is a State of Mind
#pragma GCC optimize("O2,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define debugp(x,y) cerr<<#x<<' '<<#y<<" is "<<x<<' '<<y<<endl;
#define debugl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p<<" ";cerr<<endl;
#define debugpl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p.first<<" "<<p.second<<" , ";cerr<<endl;

#define int long long
typedef vector<int> vi;
typedef pair<int,int> pii;
typedef pair<int,pii> ipii;
#define pb push_back
#define fi first
#define se second
#define sz(x) (int)(x).size()
#define rdint(x,y) rnd()%(y-x+1)+x

const int inf=4e18+5;
const int mod=1e9+7;
const int mod2=998244353;
const int mod3=1e9+9;
const int maxn=2e5+5;

vi adj[maxn];
vector<pii> qr[maxn];
int dp[maxn];
int a[maxn];
int ans[maxn];

void dfs(int x,int p){
	dp[x]=a[x];
	for(int i:adj[x]){
		if(i==p)continue;
		dfs(i,x);
		dp[x]+=dp[i];
	}
}

void rr(int x,int p){
	for(auto [i,q]:qr[x]){
		ans[q]=dp[i];
	}
	for(int i:adj[x]){
		if(i==p)continue;
		dp[x]-=dp[i];
		dp[i]+=dp[x];
		rr(i,x);
		dp[i]-=dp[x];
		dp[x]+=dp[i];
	}
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,q;cin>>n>>q;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=0;i<n-1;i++){
		int x,y;cin>>x>>y;
		adj[x].pb(y);
		adj[y].pb(x);
	}
	dfs(1,0);
	for(int i=0;i<q;i++){
		int r,x;cin>>r>>x;
		qr[r].pb({x,i});
	}
	rr(1,0);
	for(int i=0;i<q;i++)cout<<ans[i]<<'\n';
}
