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

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n; cin>>n;
	vll arr(n); fa(i,n) cin>>arr[i];
	vll odd(n), even(n);
	even[0] = arr[0];
	odd[0] = 0;
	fab(i,1,n){
		even[i] = even[i-1];
		odd[i] = odd[i-1];
		if(i%2==0){
			even[i] += arr[i];
		}else{
			odd[i] += arr[i];
		}
	}
	map <ll, ll> m ;
	m[0] = 1;
	ll res = 0;
	fa(i,n){
		res += m[odd[i]-even[i]];
		m[odd[i]-even[i]]++;
	}
	cout<<res<<"\n";
	return 0;
}
