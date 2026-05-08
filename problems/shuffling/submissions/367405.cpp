

#include <iostream>
#include <vector>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;

/*/
ll dfs(ll l, ll n1) some how this is not working
{
	if (l>n) 
	{
		if (n1==0) return 1;
		else return 0;
	}
	if (n1<0 || n1>ps[righ[l]]-righ[l]+l) return 0;
	if (dp[l][n1]!=-1) return dp[l][n1];
	ll ans = dfs(l+1, n1+ ps[righ[l]]-ps[righ[l-1]]) + dfs(l+1, n1+ ps[righ[l]]-ps[righ[l-1]]-1);
	dp[l][n1]= ans;
	return ans;
}
* /*/
	
int main()
{
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(false);
	ll mod = 1000000007;
	ll n;
	vector<vector<ll> > dp(3001, vector<ll> (3001));
	ll righ[3001], ps[3001];
	ll m, l, r;
	string s;
	cin >> n >> m;
	cin >> s;
	ps[0]=0;
	righ[0]=0;
	for (ll i=1; i<=m; ++i)
	{
		cin >> l >> r;
		righ[l]=max(max(righ[l], l),r);
	
	}
	for (ll i=1; i<=n; ++i)
	{
		ps[i]=ps[i-1];
		if (s[i-1] == '1') ps[i]+=1;
		righ[i] = max(righ[i],i);
		righ[i] = max(righ[i],righ[i-1]);
	}
	//for (ll i=1; i<=n; ++i) cout << righ[i] << endl;
	for (ll i=0; i<3001; ++i) {for (ll j=0; j<3001; ++j) dp[i][j]=0;}
	dp[0][0]=1; // define dp as no. of way to shuffle up to i using j '1's
	for (ll i=1; i<=n; ++i)
	{
		// righ[i] is r, the reduced state
		ll maxj = min(i, ps[righ[i]]); // j can not exceed element considered so far and no. of 1s avaiable in range
		ll minj = max((ll) 0, ps[righ[i]]-righ[i]+i); // j can not be lower than total no. of 1s - element after i to r otherwise nowhere to place 1s
		for (ll j=minj; j<=maxj; ++j)
		{
			dp[i][j] = dp[i-1][j]%mod; // placing 0
			if (j) {dp[i][j] +=dp[i-1][j-1]; dp[i][j]%=mod;} // placing 1
		}
	}
	
	cout << dp[n][ps[n]]%mod << endl;
	
	return 0;
}