/*
 Problem log:
	Gay ass monotonicity detection.Then apply bs search on it to find the update range.
 */
//#pragma GCC optimize("O3,unroll-loops")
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
#define all(a) a.begin(), a.end()
#define f(a) for(ll _ = 0; _<a; _++)   
#define fa(i,a) for(ll i = 0; i<a; i++)
#define fab(i,a,b) for(ll i = a; i<b; i++)
#define rf(a) for (ll _ = (a)-1; _ >= 0; --_)
#define rfa(i, a) for (ll i = (a)-1; i >= 0; --i)
#define rfab(i, a, b) for (ll i = (b)-1; i >= a; --i)
#define inf LLONG_MAX/2
#define ninf LLONG_MIN/2  
#define input(a,b) a b;cin>>b
using namespace std;
ll ft[(ll)1e5+5];
ll ls(ll x){
	return (x & (-x));
}

void update(ll l, ll r, ll v){         	// Updates from l to r inclusive
	r++;                                 	// Update the difference at r+1 not r
	for(; l <= 1e5+1; l += ls(l)) ft[l] += v;	// Add v to the difference at l
	for(; r <= 1e5+1; r += ls(r)) ft[r] -= v;	// Subtract v to the difference at r+1
}

ll query(ll p){                         	// Returns the element at p
	ll sum = 0;
	for(; p; p -= ls(p)) sum += ft[p];
	return sum; 
}	

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	fa(i, 1e5+5) ft[i] = 0;
	input(ll, n);
	ll ans = 0;
	f(n){
		input(ll, a);
		ll l = 0, r = 1e5;
		ll lb = -1;
		while(l<=r){
			ll mid = (l+r)/2;
			if(mid+query(mid+1)<a){
				lb = mid;
				l = mid + 1;
			}else r = mid-1;
		}
		l = 0, r = 1e5;
		ll ub = -1;
		while(l<=r){
			ll mid = (l+r)/2;
			if(mid+query(mid+1)>a){
				ub = mid;
				r = mid - 1;
			}else{
				l = mid + 1;
			}
		}
		if(lb!=-1)update(1, lb+1, 1);
		if(ub!=-1)update(ub+1,1e5+1, -1);
		input(ll, q);
		fa(i,q){
			input(ll,x);
			ans += x;
			ans %= ((ll)1e5+1);
			ans += query(ans+1);
			cout<<ans<<endl;
		}
	}
	return 0;
}
                                                              
