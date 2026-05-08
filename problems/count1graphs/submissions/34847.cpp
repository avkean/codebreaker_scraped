#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#include <ext/rope>
using namespace __gnu_cxx;

typedef tree<long long, null_type, less<long long>,
rb_tree_tag, tree_order_statistics_node_update> pbds;
//less_equal for identical elements

//#define DEBUG

#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__);
#else
#define debug(...)
#endif
#define sf scanf
#define pf printf
#define fi first
#define se second
#define pb emplace_back
#define sz(x) (int)x.size()
#define mnto(x,y) x=min(x,(__typeof__(x))y)
#define mxto(x,y) x=max(x,(__typeof__(x))y)
#define INF 1023456789
#define LINF 1023456789123456789
#define all(x) x.begin(), x.end()
typedef long long ll;
typedef long double ld;
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
typedef tuple<int, int, int> iii;
typedef tuple<int, int, int, int> iiii;
typedef vector<int> vi;
typedef vector<ii> vii;
typedef vector<pll> vll;

int t,n,a[200005],cnt[200005];
bool p[200005];
ll fac[200005];
vector<int> v,cnts;

#define mod 998244353

ll fpow(ll x,ll k){
	if(k==0)return 1;
	ll tmp=fpow(x,k/2);
	ll res=tmp*tmp;
	res%=mod;
	if(k%2==1)res*=x,res%=mod;
	return res;
}

ll inv(ll x){
	return fpow(x,mod-2);
}

int cgcd(int a,int b){
	if(b==0)return a;
	return cgcd(b,a%b);
}

int main(){
	memset(p,true,sizeof p);
	p[0]=p[1]=false;
	for(int i=2;i<=450;++i){
		if(p[i]){
			for(int j=i*i;j<=200000;j+=i)p[j]=false;
		}
	}
	fac[1]=1;
	for(int i=2;i<=200000;++i){
		fac[i]=fac[i-1]*i;
		fac[i]%=mod;
	}
	sf("%d",&t);
	while(t--){
		sf("%d",&n);
		for(int i=0;i<n;++i){
			sf("%d",&a[i]);++cnt[a[i]];
		}
		int gcd=-1;
		for(int i=1;i<=n;++i){
			if(cnt[i]==0)continue;
			cnts.pb(cnt[i]);
			if(gcd==-1)gcd=cnt[i];
			else gcd=cgcd(gcd,cnt[i]);
		}
		for(int i=2;i<=450;++i){
			if(p[i]&&gcd%i==0){
				v.pb(i);
				while(gcd%i==0)gcd/=i;
			}
		}
		ll s=0;
		if(gcd!=1)v.pb(gcd);
		for(int i=0;i<(1<<sz(v));++i){
			int cnt=0;ll k=1;
			for(int j=0;j<sz(v);++j){
				if(i&(1<<j)){
					++cnt;
					k*=v[j];
				}
			} 
			ll t=fac[n/k];
			for(int x:cnts){
				t*=inv(fac[x/k]);
				t%=mod;
			}
			if(cnt%2==0)s=(s+t)%mod;
			else s=(s+mod-t)%mod;
		}
		s=(s*inv(n))%mod;
		v.clear();
		cnts.clear();
      	for(int i=0;i<n;++i){
          	cnt[a[i]]=0;
        }
		pf("%lld\n",s);
	}
}
