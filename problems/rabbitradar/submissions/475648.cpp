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
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
ll const mod = 1e9 + 7;
bool fir = 1;
ll counter = 0;
ll dp[2000005];
vector<pi> pt;
ll sum[2];
int main()
{
	ll n,m , r;
	input3(n, m, r);
	pt.resize(n+m);
	for (ll i=0; i<n; ++i) {input(pt[i].f); pt[i].s = 1;}
	for (ll i=n; i<n+m; ++i)  {input(pt[i].f); pt[i].s = 0;}
	sort(all(pt));
	ll ind = -1;
	sum[0] = sum[1] = 0;
	for (ll i=0; i<n+m; ++i)
	{
		//show2(pt[i].f, pt[i].s);
		if (fir && pt[i].s) {fir = 0; dp[i] = sum[1] = 1; continue;}
		while (ind+1 < i && pt[ind+1].f + r < pt[i].f)  {ind++; sum[pt[ind].s] =  (sum[pt[ind].s] - dp[ind] + mod)%mod;}
		dp[i] = sum[1-pt[i].s];
		sum[pt[i].s]  = (sum[pt[i].s]  + dp[i])%mod;
		if (pt[i].s) print(dp[i], '\n');
	}
	return 0;
}

