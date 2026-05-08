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

ll x1[100005], x2[100005], y[100005], y2[100005];
ll gy[100005], sy[100005];

int main()
{
	ll n, m, k, ans = 0;
	input3(n, m, k);
	for (ll i=1; i<=m; ++i) gy[i] = sy[i] = 0;
	for (ll i=0; i<k; ++i)
	{
		input4(x1[i], y[i], x2[i], y2[i]);
		ll costx =  abs(x1[i]-x2[i]), costy = abs(y[i]-y2[i]);
		if (x1[i]> x2[i]) swap(x1[i], x2[i]);
		if (y[i]> y2[i]) swap(y[i], y2[i]);
		ans += costx + costy;
		// y
		ll lo = max(1LL, y[i] - costx/4), hi = min(m, y2[i] + costx/4);
		sy[lo] += costx - 4*(y[i]-lo);
		sy[hi+1] -= costx - 4*(hi-y2[i]);
		gy[lo+1] += 4;
		gy[y[i]+1] -=4;
		gy[y2[i]+1] -=4;
		gy[hi+1] +=4;
	}
	ans*=2;
	ll ret = ans;
	ll psg = 0, ps = 0;
	for (ll i=1; i<=m; ++i)
	{
		psg += gy[i];
		ps += psg + sy[i];
		ret = min(ret, ans - ps);
	}
	print(ret, '\n');
	
	return 0;
}
