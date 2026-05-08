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

ll val[100][100];
ll ps[100][100];

ll query(ll xl, ll xr, ll yl, ll yr) {return ps[xr][yr] - ps[xl-1][yr] - ps[xr][yl-1] + ps[xl-1][yl-1];}

int main()
{
	ll n, ans = 0;
	input(n);
	for (ll i=0; i<=n; ++i) for (ll j=0; j<=n; ++j) ps[i][j] = 0;
	for (ll i=1; i<=n; ++i) for (ll j=1; j<=n; ++j) 
	{
		input(val[i][j]);
		ps[i][j] = val[i][j] + ps[i-1][j] + ps[i][j-1] - ps[i-1][j-1];
	}
	for (ll i=1; i<=n-1; ++i) for (ll j=1; j<=n; ++j)
	{
		//show2(i, j);
		if (j < n)
		{
			//show(1);
			vector<ll> val1, val2;
			for (ll i2 = 1; i2 <= i; ++i2) for (ll j2=1; j2 <=j; ++j2) val1.pb(query(i2, i, j2, j));
			for (ll i2 = i+1; i2 <= n; ++i2) for (ll j2=j+1; j2 <=n; ++j2) val2.pb(query(i+1, i2, j+1, j2));
			sort(all(val1)); sort(all(val2));
			//for (ll u: val1) show(u);
			//for (ll u: val2) show(u);
			ll l = 0, r = 0;
			for (ll u: val1)
			{
				while (r < val2.size() && val2[r] <= u) r++;
				while (l < val2.size() && val2[l]  < u) l++;
				ans += max(0LL, r-l);
			}
			//show(ans);
			
		}
		if (j > 1)
		{
			//show(2);
			vector<ll> val1, val2;
			for (ll i2 = 1; i2 <= i; ++i2) for (ll j2=j; j2 <=n; ++j2) val1.pb(query(i2, i, j, j2));
			for (ll i2 = i+1; i2 <= n; ++i2) for (ll j2=1; j2 <=j-1; ++j2) val2.pb(query(i+1, i2, j2, j-1));
			sort(all(val1)); sort(all(val2));
			ll l = 0, r = 0;
			for (ll u: val1)
			{
				while (r < val2.size() && val2[r] <= u) r++;
				while (l < val2.size() && val2[l]  < u) l++;
				ans += max(0LL, r-l);
			}
			//show(ans);
		}
	}
	print(ans, '\n');
	return 0;
}

