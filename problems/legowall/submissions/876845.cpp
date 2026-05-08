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
const int maxn=5e5+5;

int dp[2][805];
int ncr[805][805];
int w,h;
int l[805],a[805],d[805];

int fexp(int x,int y){
	if(y==0)return 1;
	if(y==1)return x;
	int t=fexp(x,y/2);
	return (((t*t)%mod)*fexp(x,y%2))%mod;
}

void hhw(){
	//debug(1)
	for(int i=0;i<705;i++)ncr[i][0]=1;
	for(int i=1;i<705;i++){
		for(int j=1;j<=i;j++){
			ncr[i][j]=(ncr[i-1][j-1]+ncr[i-1][j])%mod;
			ncr[i][j]%=mod;
		}
	}
	
	dp[0][0]=1;
	for(int i=1;i<=w;i++){
		memset(dp[i%2],0,sizeof(dp[i%2]));
		for(int j=1;j<=h;j++){
			for(int p=0;(p+j)<=h;p++){
				//if(p==0&&i!=1)continue;
				dp[i%2][j]+=(dp[(i-1)%2][p]*ncr[h-p][j])%mod;
				dp[i%2][j]%=mod;
			}
		}
	}
	int c=(w-1)%2;
	int ans=0;
	//debug(ncr[3][2])
	//debugl(dp[2])
	for(int i=0;i<=h;i++)ans+=dp[c][i],ans%=mod;
	cout<<ans<<'\n';
}

void ww(){
	//debug(2)
	l[0]=1;l[1]=1;
	a[0]=1;a[1]=1;
	for(int i=2;i<=w;i++){
		l[i]=(l[i-1]+l[i-2])%mod;
		a[i]=fexp(l[i],h);
	}
	for(int i=1;i<=w;i++){
		for(int j=0;j<=i;j++){
			d[i]+=(a[j]*dp[0][i-j])%mod;
			d[i]%=mod;
		}
		dp[0][i]=(a[i]-d[i]+mod)%mod;
	}
	cout<<dp[0][w]<<'\n';
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	cin>>w>>h;
	
	if(w==2){
		int ans=1;
		for(int i=0;i<h;i++){
			ans*=2;
			ans%=mod;
		}
		cout<<ans-1<<'\n';
		return 0;
	}else if(h==2){
		if(w==1)cout<<1<<'\n';
		else cout<<2<<'\n';
		return 0;
	}
	
	if(w>h)hhw();
	else ww();
	
	
}
