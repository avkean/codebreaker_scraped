#include <bits/stdc++.h>
//#include "includeall.h"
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
//typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll const mod = 998244353;

ll n;
ll a[3], dp[100][15][15][15][2][2][2][2][2][2];

ll dfs(ll idx = 63, ll mod1 = 0, ll mod2 = 0, ll mod3 = 0, ll bound1 = 1, ll bound2 = 1, ll bound3 = 1, ll can1 = 0, ll can2 = 0, ll can3=  0)
{
	if (idx < 0) return ll(mod1==0 && mod2==0 && mod3==0 && can1 && can2 && can3);
	if (dp[idx][mod1][mod2][mod3][bound1][bound2][bound3][can1][can2][can3]!=-1) return dp[idx][mod1][mod2][mod3][bound1][bound2][bound3][can1][can2][can3];
	ll ret = 0;
	for (ll i=0; i<2; ++i) for (ll j=0; j<2; ++j)
	{
		ll k = i^j;
		if (bound1 && i == 1 && ((n & (1LL << idx)) == 0)) continue;
		if (bound2 && j == 1 && ((n & (1LL << idx)) == 0)) continue;
		if (bound3 && k == 1 && ((n & (1LL << idx)) == 0)) continue;
		ll new1 = bound1, new2 = bound2, new3 = bound3;
		if (i==0 && (n & (1LL << idx))) new1 = 0;
		if (j==0 && (n & (1LL << idx))) new2 = 0;
		if (k==0 && (n & (1LL << idx))) new3 = 0;
		ret  = (ret + dfs(idx - 1, (mod1 + ((1LL << idx)*i)%a[0])%a[0], (mod2 + ((1LL << idx)*j)%a[1])%a[1], (mod3 + ((1LL << idx)*k)%a[2])%a[2], new1, new2, new3, can1|i, can2|j, can3|k))%mod;
	}
	//cout << idx << ' ' << mod1 << ' ' << mod2 << ' ' << mod3 << ' ' << bound1 << ' ' << bound2 << ' ' << bound3 << endl;
	//show(ret);
	return dp[idx][mod1][mod2][mod3][bound1][bound2][bound3][can1][can2][can3] = ret;
	
}


int main()
{
	cin >> n;
	for (ll i=0; i<3; ++i) cin >> a[i];
	for (ll i=0; i<64; ++i) for (ll j=0; j<=10; ++j) for (ll k=0; k<=10; ++k) for (ll k2= 0; k2 <=10; ++k2) for (ll k3=0; k3<2; ++k3) for (ll k4= 0; k4 < 2; ++k4) for (ll k5= 0; k5 < 2; ++k5)  for (ll k6= 0; k6 < 2; ++k6) for (ll k7= 0; k7 < 2; ++k7) for (ll k8= 0; k8 < 2; ++k8)dp[i][j][k][k2][k3][k4][k5][k6][k7][k8] = -1;
	cout << dfs(63, 0, 0, 0, 1, 1,1) << endl;
	return 0;
}
