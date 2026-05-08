#include<bits/stdc++.h>
using namespace std;
 
typedef long long ll;

#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pb push_back
#define debug(x) cerr<<#x<<"="<<x<<endl
#define pq priority_queue
#define inf 1ll<<60
#define rep(i,a,b) for (ll i=a;i<(b);i++)
#define MP make_pair
#define SZ(x) (int(x.size()))
#define mod 1000000007
#define ALL(x) x.begin(),x.end()
#define endl "\n"
void inc(ll &a,ll b) {a=(a+b)%mod;}
void dec(ll &a,ll b) {a=(a-b+mod)%mod;}
int lowbit(ll x) {return x&(-x);}

const ll maxn = 2222;
ll alist[maxn],pre[maxn];

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	//freopen("i.txt", "r", stdin);
	ll n,a,b;cin>>n>>a>>b;
	rep(i,1,n+1){
		cin>>alist[i];
		pre[i]=pre[i-1]+alist[i];
	}
	if(a==1){//wtf was the setter on, making a 2 in 1 dp problem 
		ll ans=(1ll<<45)-1;
		for(ll i=44;i>=0;i--){//log(Y*N) = 40.8... < 41
			ll dp[n+1];memset(dp,63,sizeof dp);//dp[i] is up to position i, how many groups
			dp[0]=0;
			ll best=ans-(1ll<<i); //try to avoid turning on the ith bit
			rep(j,1,n+1){
				rep(k,1,j+1){
					ll sum=pre[j]-pre[k-1];
					if((sum & best) == sum){ //bits of a are all subset of best, resulting or sum will not on a bit not on in best
						dp[j]=min(dp[j],dp[k-1]+1);
					}
				}
			}
			if(dp[n]<=b)ans=best;
		}
		cout<<ans<<endl;
	}else{
		ll ans=(1ll<<45)-1;
		for(ll i=44;i>=0;i--){
			ll best=ans-(1ll<<i);
			bool dp[n+1][n+1];memset(dp,0,sizeof dp);//dp[i][j] is up to position i with j groups
			dp[0][0]=1;
			rep(j,1,n+1){
				rep(k,1,j+1){
					rep(l,1,j+1){
						ll sum=pre[j]-pre[l-1];
						if((sum&best)==sum){
							dp[j][k]|=dp[l-1][k-1];
						}
					}
				}
			}
			bool ok=0;
			rep(j,a,b+1)ok|=dp[n][j];
			if(ok)ans=best;
		}
		cout<<ans<<endl;
	}
	return 0;
}


