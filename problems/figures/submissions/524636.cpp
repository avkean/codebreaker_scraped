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

ll dp[285114][25];
ll ps[285114];

ll dfs(ll x, ll bit)
{
	if (bit==0) return ll(x <= 9);
	if (dp[x][bit]!=-1) return dp[x][bit];
	ll ret = 0;
	for (ll i=0; i<10; ++i)
	{
		if (i*(1LL << bit) > x) break;
		ret += dfs(x - i*(1LL << bit), bit-1);
	}
	return dp[x][bit] = ret;
}

string solve(ll v, ll r)
{
	//show2(v, r);
	string ans = "";
	for (ll i=20; i>=1; --i)
	{
		ll now = 0;
		while (r > dfs(v-now*(1LL << i), i-1)) {r -= dfs(v-now*(1LL << i), i-1); now++;}
		if (ans.length() || now > 0) ans += (char) ('0'+now);
		v -= now*(1LL << i);
		//show(now);
	}
	ans += (char) ('0'+v);
	return ans;
	
	
}


int main()
{
	ll t, x;
	input(t);
	ll idx = 0, sum = 0;
	while (sum < 1e16)
	{
		for (ll i=0; i<=20; ++i) dp[idx][i] = -1;
		sum += dfs(idx, 20);
		ps[idx] = sum;
		idx++;
		//show(sum);
	}
	while (t--) 
	{
		input(x);
		if(x==1) {print(0LL, '\n'); continue;}
		ll v = lb(ps, ps + idx, x)-ps;
		cout << solve(v, x-ps[v-1]) << endl;
		
	}
	return 0;
}

