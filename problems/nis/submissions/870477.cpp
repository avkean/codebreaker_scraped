//#pragma GCC optimize("O3, unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(),a.end()
#define f(a) for(ll _ = 0; _<a; _++)
#define fa(i,a) for(ll i = 0; i<a; i++)
#define fab(i,a,b) for(ll i = a; i<b; i++)
#define rf(a) for(ll _ = (a)-1; _>=0; _--)
#define rfa(i,a) for(ll i = (a)-1; i>=0; i--)
#define rfab(i,a,b) for(ll i = (b)-1; i>=a; i--)
#define inf LLONG_MAX/2
#define ninf LLONG_MIN/2

using namespace std;
const ll mod = 1e9+7;
struct BIT {
    int n;
    vector<ll> bit;	
    BIT(int n): n(n), bit(n+1,0) {}

    inline void update(int i, ll v){
        for(++i; i<=n; i+=i&-i) bit[i]=(bit[i]+v)%mod;
    }
    inline ll query(int i){
        ll s=0;
        for(++i; i>0; i-=i&-i) s=(s+bit[i])%mod;
        return s;
    }
    inline ll range(int l, int r){
        if(l>r) return 0;
        return query(r) - (l?query(l-1):0);
    }
}*fw;


int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n; cin>>n;
	vll arr(n);
	fa(i,n) cin>>arr[i];
	vll val = arr;
	sort(all(val));
	val.erase(unique(all(val)),val.end());
	for(auto &x:arr){
		x = lower_bound(all(val),x) - val.begin();
	}
	fw = new BIT((ll)val.size());
	ll res = 0;
	fa(i,n){
		res++;
		ll temp = fw->range(0,arr[i]-1);
		res+=temp;
		res%=mod;
		fw->update(arr[i],temp+1);
	}
	cout<<res<<"\n";
	return 0;
}
