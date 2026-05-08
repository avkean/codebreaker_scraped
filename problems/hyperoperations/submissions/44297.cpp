//雪花飄飄北風嘯嘯
//天地一片蒼茫

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define ll unsigned long long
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

ll qexp(ll b,ll p,ll m,ll &f){
    ll res=1;
    while (true){
    	if (p&1){
    		res*=b;
        	if (res>=m) res%=m,f=1;
        }
        p>>=1;
        if (p==0) break;
        b*=b;
        if (b>=m) b%=m,f=1;
    }
    return res+f*m;
}

ll totient(ll n) {
    ll res=n;
    for (ll x=2;x*x<=n;x++){
        if (n%x==0){
            res-=res/x;
            while (n%x==0) n/=x;
        }
    }
    if (n>1) res-=res/n;
    return res;
}

ll tet(ll b,ll p,ll m,ll &f){
	if (b==0) return (p+1)%2;
	if (p==0) return 1;
	if (m==1){
		f=1;
		return f;
	}
	
	p=tet(b,p-1,totient(m),f);
	ll val=qexp(b,p,m,f);
	return val+f*m;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	
	int TC;
	cin>>TC;
	while (TC--){
		ll t,a,b,m;
		cin>>t>>a>>b>>m;
		
		ll f=0;
		
		if (t==1) cout<<(a+b)%m<<endl;
		if (t==2) cout<<(a*b)%m<<endl;
		if (t==3) cout<<qexp(a,b,m,f)%m<<endl;
		if (t==4) cout<<tet(a,b,m,f)%m<<endl;
	}
}
