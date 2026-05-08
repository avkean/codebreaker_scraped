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
ll dp[5005], dp2[5005];
int main()
{
	ll n,d, x, s, a, b;
	input2(n,d);
	fill(dp, dp+d+1, 0);
	for (ll j=0; j<n; ++j)
	{
		fill(dp2, dp2+1, 0);
		input4(x, s, a, b);
		ll bit = 0;
		for (ll i=d; i>=a; --i) dp2[i] = dp[i-a] + x;
		s-=1;
		while (s > 0)
		{
			ll now = min(s, (1LL<<bit));
			if (now*b > d) break;
			//show(now);
			for (ll i=d; i>=a+now*b; --i) dp2[i] = max(dp2[i], dp2[i -b*now] + x*now);
			s-= now;
			bit++;
			//for (ll i=0; i<=d; ++i) show2(i, dp[i]);
		}
		for (ll i=0; i<=d; ++i) dp[i] = max(dp[i], dp2[i]); 
	}
	ll ans = *max_element(dp, dp+d+1);
	print(ans, '\n');
	return 0;
}
