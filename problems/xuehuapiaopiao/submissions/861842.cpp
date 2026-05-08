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
struct skib{
	ll a, b, i;
};
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n; 
	cin>>n;
	vll arr(n);
	fa(i,n) cin>>arr[i];
	ll q;
	cin>>q;
	vector<skib> query;
	map<ll,ll>m;
	fa(i,q){
		ll a, b, k; cin>>a>>b>>k;
		--a; --b;
		query.pushb({a-1,k,i});
		query.pushb({b,k,i});
	}
	sort(all(query), [](skib a, skib b){
		return a.a < b.a;
	});
	vll res(q,-1);
	ll j = 0;
	fa(i,q*2){
		while(j<=query[i].a){
			m[arr[j]] ++;
			j++;
		}
		if(res[query[i].i]==-1) res[query[i].i] = m[query[i].b];
		else res[query[i].i] = abs(m[query[i].b]-res[query[i].i]);
	}
	fa(i,q) cout<<res[i]<<"\n";
	return 0;
}
