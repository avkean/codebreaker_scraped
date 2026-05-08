// Super Idol的笑容
//    都没你的甜
//  八月正午的阳光
//    都没你耀眼
//  热爱105°C的你
// 滴滴清纯的蒸馏水

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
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

bool prime[10000005];
vector<int> primes;

unsigned n,k;

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	memset(prime,true,sizeof(prime));
	
	rep(x,2,10000005) if (prime[x]){
		primes.pub(x);
		for (ll y=(ll)x*x;y<10000005;y+=x) prime[y]=false;
	}
	
	cin>>n>>k;
	mt19937 rng(k);
	
	int a;
	vector<unsigned> v1={0},v2={0};
	
	rep(x,1,n+1){
		v1.pub(rng());
	}
	rep(x,1,n+1){
		v2.pub(rng());
	}
	
	rep(y,0,sz(primes)){
		rep(x,1,n/primes[y]+1){
			if (x*primes[y]>n) break;
			
			v1[x*primes[y]]+=v1[x];
			v2[x*primes[y]]+=v2[x];
		}
	}
	
	rep(x,1,n+1) v1[x]*=v2[x];
	
	rep(y,0,sz(primes)){
		rep(x,n/primes[y]+1,1){
			if (x*primes[y]>n) break;
			v1[x*primes[y]]-=v1[x];
		}
	}
	
	rep(x,1,n+1) cout<<v1[x]<<" "; cout<<endl;
}