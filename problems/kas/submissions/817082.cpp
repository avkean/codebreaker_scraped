/*
 */

//#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>

#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>
#define iter vector<ll>::iterator
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define f(a) for(ll _ = 0; _ < a; _++)
#define fa(i,a) for(ll i = 0; i < a; i++)
#define fab(i,a,b) for(ll i = a; i < b; i++)
#define rf(a) for (ll _ = (a)-1; _ >= 0; --_)
#define rfa(i,a) for (ll i = (a)-1; i >= 0; --i)
#define rfab(i,a,b) for (ll i = (b)-1; i >= a; --i)
#define inf LLONG_MAX/2
#define ninf LLONG_MIN/2
#define input(a,b) a b; cin >> b

using namespace std;


int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    const int off = 100000;
	int n; cin>>n;
	vector<int> arr(n);
	int sum = 0;
	fa(i,n){
		cin>>arr[i];
		sum += arr[i];
	}
	vector<vector<int>> dp(n, vector<int>(200001, -1000000));
	dp[0][off+arr[0]] = arr[0];
	dp[0][off-arr[0]] = arr[0];
	dp[0][off] = 0;
	fab(i,1,n){
		fa(j,200001){
			dp[i][j] = dp[i-1][j];
			if(j-arr[i]>=0) dp[i][j] = max(dp[i][j], dp[i-1][j-arr[i]]+arr[i]);
			if(j+arr[i]<=200000) dp[i][j] = max(dp[i][j], dp[i-1][j+arr[i]]+arr[i]);
		}
	}
	cout<< sum - dp[n-1][off]/2;
    return 0;
}
