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

// So fking math

// dp[i] -> sum of APSP distance of all (i-1)! combination of tree
// s[i] -> sum of distance from i to all other node 
// dp[i] = (sum of s[x] for all 1 <= x <= i)/2

// dp[i] -> sum of (s[x] + (i-2)!*(i-1) + dp[i-1]) for 1 < x < n 
// dp[i] = 2*dp[i-1] + (i-1) *  ((i-2)!*(i-1) + dp[i-1])
// dp[i] = (i+1)*dp[i-1] + (n-1)*(n-1)!

ll const mod = 1e9 + 7;
ll fact[1000005], dp[1000005];

int main()
{
	ll n;
	input(n);
	fact[0] = 1;
	for (ll i=1; i<=n; ++i) fact[i] = fact[i-1]*i%mod;
	dp[1] = 0;
	for (ll i=2; i<=n; ++i) {dp[i] = ((i+1)*dp[i-1]%mod + (i-1)*fact[i-1]%mod)%mod; }
	print(dp[n], '\n');
	return 0;
}

