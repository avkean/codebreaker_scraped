#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
#include <algorithm>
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
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
ll const INF = LLONG_MAX/2;
// IDEA: 
// 1*no. + 2*no. + ....
// each trandition a is reduced by total no. (like AP)
// Transition: dp[i][j] dp[i-k][k] + (b used)  -> take b from 0, 1,..., no.
ll dp[505][5005]; // dp[a][x] minimum r needed to make x dresses using maximum of a gems
void init()
{
	for (ll i=0; i<=500; ++i) fill(dp[i], dp[i]+5005, INF);
	for (ll i=0; i<=500; ++i) dp[i][0] = 0;
	for (ll i=0; i<=5000; ++i) dp[0][i] = i*(i-1)/2;
	for (ll i=1; i<=500; ++i)
	{
		for (ll j=1; j<=5000; ++j)
		{
			for (ll k=0; k<=min(i, j); ++k)
			{
				dp[i][j] = min(dp[i][j], dp[i-k][k] + (j-k)*(j-k-1)/2);
			}
		}
	}
	
	
}

int main()   
{
	init();
	ll t, a, b;
	input(t);
	while (t--)
	{
		input2(a, b);
		ll lo = 1, hi = 5000;
		while (lo!=hi)
		{
			ll mid = (lo+hi+1)/2;
			if (dp[a][mid]<=b) {lo = mid;}
			else {hi = mid-1;}
		}
		print(lo, '\n');
	}
	return 0;
}
