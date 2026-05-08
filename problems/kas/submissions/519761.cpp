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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll n, maxsum = 0, bn[505];
ll const INF = 1e13;


int main()
{
	input(n);
	for (ll i=0; i<n; ++i) {input(bn[i]);maxsum += bn[i];}
	vector<ll> prevv(2*maxsum + 1, INF);
	prevv[maxsum]  = 0;
	for (ll i=0; i<n; ++i)
	{
		vector<ll> dp(2*maxsum + 1, INF);
		for (ll j=0; j<=2*maxsum; ++j)
		{
			if (j >= bn[i]) dp[j] = min(dp[j], prevv[j-bn[i]]);
			if( j+ bn[i] <= 2*maxsum) dp[j] = min(dp[j], prevv[j+bn[i]]);
			dp[j] = min(dp[j], prevv[j] + bn[i]);
		}
		swap(dp, prevv);
	}
	print(maxsum - (maxsum - prevv[maxsum])/2, '\n');
	
	
	return 0;
}
