#include <bits/stdc++.h>
//#include "bits_stdc++.h"
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define show4(x,y,z, a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

string s;
ll n;
ll dp[800][800][3][3];
ll const mod = 1e9 + 7;
ll nxt[800];

ll dfs(ll l = 0, ll r = n-1, ll k1 = 0, ll k2 = 0)
{
	if (l > r) return 1;
	if (dp[l][r][k1][k2] !=-1) return dp[l][r][k1][k2];
	ll ret = 0;
	for (ll i=0; i<3; ++i) 
	{
		for (ll ii = 0; ii < 3; ++ii)
		{
			if ((ll(i>0)^(ll(ii>0))) == 0) continue; // exactly one is coloured
			// ensure no adj element if of same colour
			if (i && k1 == i) continue;
			if (ii && nxt[l]==r && k2==ii) continue;
			ret = (ret + dfs(l+1, nxt[l]-1, i, ii)*dfs(nxt[l]+1, r, ii, k2))%mod;
		}
	}
	return dp[l][r][k1][k2] = ret;
	
	
}



int main()
{
	cin >> s;
	n = s.length();
	for (ll i=0; i<n; ++i) for (ll j=0; j<n; ++j) for (ll k=0; k<3; ++k) for (ll k2=0; k2<3; ++k2) dp[i][j][k][k2] = -1;
	vector<ll> stk;
	for (ll i=0; i<n;++i) 
	{
		if (s[i]=='(') {stk.pb(i);}
		else {nxt[stk.back()] = i; stk.pop_back();}
	}
	print(dfs(), '\n');
	
}
