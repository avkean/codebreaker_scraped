#include<bits/stdc++.h>
using namespace std;
 
typedef long long ll;

#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pb push_back
#define debug(x) cerr<<#x<<"="<<x<<endl
#define inf 1ll<<60
#define rep(i,a,b) for (ll i=a;i<(b);i++)
#define MP make_pair
#define mod (ll)998244353
#define SZ(x) (int(x.size()))
#define ALL(x) x.begin(),x.end()
#define endl "\n"
ll lowbit(ll x) {return x&(-x);}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
	ll n,t;cin>>n>>t;
	ll a[n+1],mp[n+1],dp[n+1],b[n+1];
	rep(i,1,n+1){
		cin>>a[i];
		mp[a[i]]=i;
	}
	while(t--){
		rep(i,1,n+1)cin>>b[i];
		dp[0]=0;
		rep(i,1,n+1)dp[i]=1;
		rep(i,2,n+1){
			//debug(i);
			rep(j,1,i){
				//debug(j);
				if(mp[b[j]]<mp[b[i]]){
					dp[i]=max(dp[i],dp[j]+1);
				}
			}
		}
		ll ans=0;
		//rep(i,1,n+1)cout<<dp[i]<<" ";
		//cout<<endl;
		rep(i,1,n+1)ans=max(ans,dp[i]);
		cout<<ans<<endl;
		memset(dp,0,sizeof dp);
		memset(b,0,sizeof b);
	}
	return 0;
}



