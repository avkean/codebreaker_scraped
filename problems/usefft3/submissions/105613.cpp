// Super Idol的笑容
//    都没你的甜
//  八月正午的阳光
//    都没你耀眼
//  热爱105°C的你
// 滴滴清纯的蒸馏水

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define int long long
#define ll long long
#define ii pair<ll,ll>
#define iii pair<ii,ll>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << ": " << x << endl

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

#define indexed_set tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update>
//change less to less_equal for non distinct pbds, but erase will bug

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int MOD=998244353;

ll qexp(ll b,ll p,int m){
    ll res=1;
    while (p){
        if (p&1) res=(res*b)%m;
        b=(b*b)%m;
        p>>=1;
    }
    return res;
}

ll inv(ll i){
	return qexp(i,MOD-2,MOD);
}

int n;
int arr[270000];
int brr[270000];
int crr[270000];
string f[20];

int layer[20]; //0=and layer,1=xor layer

int invert;

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	cin>>n;
	rep(x,0,1<<n) cin>>arr[x];
	rep(x,0,1<<n) cin>>brr[x];
	rep(x,0,n) cin>>f[x];
	
	rep(x,0,n){
		if (f[x][0]=='1'){
			invert^=(1<<x);
			for (auto &it:f[x]) it^=1;
		}
		
		int cnt=0;
		for (auto it:f[x]) cnt+=(it-'0');
		
		if (cnt==0){ //xor convolution
			//compress A and B 
			
			rep(y,0,1<<n) if ((y&(1<<x))==0){
				arr[y]=(arr[y]+arr[y^(1<<x)])%MOD;
				arr[y^(1<<x)]=0;
			}
			rep(y,0,1<<n) if ((y&(1<<x))==0){
				brr[y]=(brr[y]+brr[y^(1<<x)])%MOD;
				brr[y^(1<<x)]=0;
			}
			
			layer[x]=1;
		}
		if (cnt==1){ //and convolution
			if (f[x]=="0100"){ //swap A
				rep(y,0,1<<n) if ((y&(1<<x))==0) swap(arr[y],arr[y^(1<<x)]);
			}
			else if (f[x]=="0010"){ //swap B
				rep(y,0,1<<n) if ((y&(1<<x))==0) swap(brr[y],brr[y^(1<<x)]);
			}
			//else normal and
		}
		else if (cnt==2){ //xor convolution
			if (f[x]=="0101"){ //compress A to 0
				rep(y,0,1<<n) if ((y&(1<<x))==0){
					arr[y]=(arr[y]+arr[y^(1<<x)])%MOD;
					arr[y^(1<<x)]=0;
				}
			}
			else if (f[x]=="0011"){ //compress B to 0
				rep(y,0,1<<n) if ((y&(1<<x))==0){
					brr[y]=(brr[y]+brr[y^(1<<x)])%MOD;
					brr[y^(1<<x)]=0;
				}
			}
			//else normal xor
			
			layer[x]=1;
		}
		else if (cnt==3){ //and convolution
			invert^=(1<<x);
			rep(y,0,1<<n) if ((y&(1<<x))==0) swap(arr[y],arr[y^(1<<x)]);
			rep(y,0,1<<n) if ((y&(1<<x))==0) swap(brr[y],brr[y^(1<<x)]);
		}
	}
	
	int sz=1;
	rep(x,0,n) if (layer[x]) sz<<=1;
	sz=inv(sz);
	
	rep(bit,0,n){
		rep(x,0,1<<n) if ((x&(1<<bit))==0){
			int &u=arr[x],&v=arr[x^(1<<bit)];
			if (layer[bit]==0) tie(u,v)=ii(v,(u+v)%MOD);
			else tie(u,v)=ii((u+v)%MOD,(u-v+MOD)%MOD);
		}
	}
	
	rep(bit,0,n){
		rep(x,0,1<<n) if ((x&(1<<bit))==0){
			int &u=brr[x],&v=brr[x^(1<<bit)];
			if (layer[bit]==0) tie(u,v)=ii(v,(u+v)%MOD);
			else tie(u,v)=ii((u+v)%MOD,(u-v+MOD)%MOD);
		}
	}
	
	rep(x,0,1<<n) crr[x]=arr[x]*brr[x]%MOD;
	
	rep(bit,0,n){
		rep(x,0,1<<n) if ((x&(1<<bit))==0){
			int &u=crr[x],&v=crr[x^(1<<bit)];
			
			if (layer[bit]==0) tie(u,v)=ii((v-u+MOD)%MOD,u);
			else tie(u,v)=ii((u+v)%MOD,(u-v+MOD)%MOD);
		}
	}
	
	rep(x,0,1<<n) cout<<crr[x^invert]*sz%MOD<<" "; cout<<endl;
}
