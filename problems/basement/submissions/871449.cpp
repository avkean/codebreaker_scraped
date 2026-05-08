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
	vll arr(n+1), check(n+1,-1);
	vector<vll> dp(n+1,vll(2));
	fab(i,1,n+1) cin>>arr[i];
	fab(i,1,n+1){
		if(check[arr[i]]==-1){
			dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
		}else{
			dp[i][0] = max(dp[i-1][1], dp[i-1][0]);
			dp[i][1] = max(i-check[arr[i]]+1+dp[check[arr[i]]][0]
							, i-check[arr[i]]+dp[check[arr[i]]][1]);
		}
		check[arr[i]] = i; 
	}
	cout<<max(dp[n][0], dp[n][1])<<"\n";
	return 0;
}
