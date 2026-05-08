#pragma GCC target("bmi,bmi2,abm,lzcnt,popcnt")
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
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;


ll mapp[505][505];

int main()
{
	ll n, m, k;
	input3(n, m, k);
	for (ll i=0; i<n; ++i) for (ll j=0; j<m; ++j) input(mapp[i][j]);
	vector<vector<ll> >prevv(m+5);
	ll ps = 0;
	for (ll i=0; i<m; ++i) {ps += mapp[0][i]; prevv[i].pb(ps);}
	for (ll i=1; i<n; ++i)
	{
		//show(i);
		vector<vector<ll> > dp(m+5);
		for (ll j=0; j<m; ++j)
		{
			//show(j);
			if (!j) {dp[j] = prevv[j]; for (ll x=0; x<dp[j].size(); ++x) dp[j][x]+= mapp[i][j];}
			else
			{
				ll idx1 = 0, idx2 = 0;
				for (ll x=0; x<k && (idx1 < dp[j-1].size() || idx2 < prevv[j].size()); ++x)
				{
					if (idx1 >= dp[j-1].size()) dp[j].pb(prevv[j][idx2++] + mapp[i][j]);
					else if (idx2 >= prevv[j].size()) dp[j].pb(dp[j-1][idx1++] + mapp[i][j]);
					else if (dp[j-1][idx1] > prevv[j][idx2]) dp[j].pb(dp[j-1][idx1++] + mapp[i][j]);
					else dp[j].pb(prevv[j][idx2++] + mapp[i][j]);
					//show(x);
				}
			}
		}
		swap(prevv, dp);
		
	}
	//for (ll u: prevv[m-1]) show(u);
	print(prevv[m-1][k-1], '\n');
	
	return 0;
}

