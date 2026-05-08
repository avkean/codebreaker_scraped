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


ll n, m, h, k;
ll const mod = 1e9 + 7;
ll constantval;
ll dp[200005];

ll exponentiation(ll x, ll n) {
    ll v = 1;
    while (n > 0) { // let the current iteration be i (0-indexed)
        if (n & 1) v = (v * x) % mod; // if i-th bit is 1, multiply x^(2^i)
        x = (x * x) % mod; // calculate x^(2^(i+1)) for the next iteration n >>= 1;
        n >>=1;
    }
    return v;
}


int main()
{
	input4(n, m, h, k);
	constantval = exponentiation(h+1, k);
	for (ll i=1; i<=k; ++i)  dp[i] = exponentiation(m, i);
	dp[k+1] = (exponentiation(m, k+1) - m*(constantval)%mod + mod)%mod;
	for (ll i=k+2; i<=n; ++i) dp[i] = (dp[i-1]*m%mod - (m-h-1)*constantval%mod*dp[i-k-1]%mod + mod)%mod;
	print(dp[n], '\n');
	return 0;
}

