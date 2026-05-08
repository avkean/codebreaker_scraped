#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
ll mod = 2520;
vector<ll> dis;
ll hashing[3000];

ll solve(ll x)
{
	if (x==0) return 0;
	string xx = to_string(x);
	ll prevv[48][2520][2];
	for (ll i=0; i<dis.size(); ++i) for (ll j=0; j<2520; ++j) prevv[i][j][0] = prevv[i][j][1] = 0;
	for (ll i=1; i<xx[0]-'0'; ++i) prevv[hashing[i]][i][0] = 1;
	prevv[hashing[xx[0]-'0']][xx[0]-'0'][1] = 1;
	for (ll i=1; i<xx.length(); ++i)
	{
		ll dp[48][2520][2];
		for (ll i=0; i<dis.size(); ++i) for (ll j=0; j<2520; ++j) dp[i][j][0] = dp[i][j][1] = 0;
		for (ll j=1; j<10; ++j) dp[hashing[j]][j][0] = 1;
		for (ll lc = 0; lc<dis.size(); ++lc)
		{
			for (ll m = 0; m<2520; ++m)
			{
				// non-bounded
				for (ll j=1; j<10; ++j)
				{
					ll newlc = lcm(dis[lc], j);
					ll newm = (m*10%mod +j)%mod;
					dp[hashing[newlc]][newm][0]+= prevv[lc][m][0];
				}
				// bounded
				for (ll j=1; j<xx[i]-'0'; ++j)
				{
					ll newlc = lcm(dis[lc], j);
					ll newm = (m*10%mod +j)%mod;
					dp[hashing[newlc]][newm][0]+= prevv[lc][m][1];
				}
				if(xx[i]-'0'!=0) 
				{
					ll newlc = lcm(dis[lc], xx[i]-'0');
					ll newm = (m*10%mod +xx[i]-'0')%mod;
					dp[hashing[newlc]][newm][1]+=prevv[lc][m][1];
				}
			}
		}
		swap(dp, prevv);
	}
	ll ans = 0;
	for (ll i=0; i<dis.size(); ++i) for (ll j=0; j<2520; ++j) if (j%dis[i]==0) ans+=prevv[i][j][0] + prevv[i][j][1];
	return ans;
	
}

void init()
{
	for (ll mask = 0; mask<(1<<9); ++mask)
	{
		ll val = 1;
		for (ll i=1; i<10; ++i) if (mask&(1<<(i-1))) val = lcm(val, i);
		dis.pb(val);
	}
	discretize(dis);
	for (ll i=0; i<dis.size(); ++i) {hashing[dis[i]] = i;}
	//show(dis.size());
}
int main()
{
	init();
	ll a,b;
	input2(a,b);
	print(solve(b)-solve(a-1),'\n');
	
	return 0;
}
