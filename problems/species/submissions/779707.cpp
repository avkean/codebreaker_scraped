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
#pragma GCC optimize("O3","unroll-loops")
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
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll dp[500005], ps[500005];
vector<ll> l[500005], r[500005];

//ll const mod = 998244353;

ll const mod = 676767676;

int main() 
{

	ll n, m;
	cin >> n >> m;
	vector<pi> q(m);
	for (ll i=0; i<m; ++i) 
	{
		cin >> q[i].f >> q[i].s; 
		q[i].f+=2; q[i].s+=2;
		l[q[i].f].pb(q[i].s);
		r[q[i].s].pb(q[i].f);
	}
	dp[0] = dp[1] = 0; dp[2] = 1;
	ps[0] = ps[1] = 0; ps[2] = 1;
	deque<pii> dq(4, mp(0, mp(0, 0))); // mp(count, mp(ps[l-2], ps[l-3]))
	for (ll i=3; i<=n + 2; ++i)
	{
		//show(i-2);
		pii rot = dq.back(); dq.pop_back();
		dq.push_front(rot);
		// Add
		for (ll u: l[i])
		{
			dq[0].f++;
			dq[0].s.f += ps[i-2]; dq[0].s.f%=mod;
			dq[0].s.s += ps[i-3]; dq[0].s.s%=mod;
		}
		// DP transition
		dp[i] = dp[i-1];
		//show(dp[i]);
		// mod 0
		dp[i] += (ps[i-2]*(dq[0].f%mod)%mod - dq[0].s.f + mod)%mod;
		dp[i]%=mod;
		//show(dp[i]);
		// mod 1
		dp[i] += ((ps[i-2]*(dq[1].f%mod))%mod + dq[1].s.s)%mod;
		dp[i]%=mod;
		//show(dp[i]);
		// mod 2
		dp[i] += (ps[i-2]*(dq[2].f%mod) + dq[2].s.f)%mod;
		dp[i]%=mod;
		//show(dp[i]);
		// mod 3
		dp[i] += (ps[i-2]*(dq[3].f%mod) -  dq[3].s.s + mod)%mod;
		dp[i]%=mod;
		//show(dp[i]);
		// Update prefix sum
		ps[i] = (dp[i] - ps[i-2] + mod)%mod;
		// Remove
		for (ll u: r[i])
		{
			ll loc = (i-u)%4;
			dq[loc].f--;
			dq[loc].s.f -= (ps[u-2] - mod); dq[loc].s.f%=mod;
			dq[loc].s.s -= (ps[u-3] - mod);dq[loc].s.s%=mod;
		}
		//show(dp[i]);
	}
	cout << dp[n + 2] << endl;
	
    return 0;
}
