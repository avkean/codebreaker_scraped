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

ll n, q, d, s[100005], x[100005], pss[100005], psx[100005];

int main()
{
	input2(n,q);
	pss[0] = 0;
	for (ll i=1; i<=n; ++i) {input(s[i]);pss[i] = pss[i-1] + s[i];}
	psx[0] = 0;
	for (ll i=1; i<=n; ++i) {input(x[i]);psx[i] = psx[i-1] + x[i];}
	while (q--)
	{
		input(d);
		ll lo = 0, hi = n;
		while (lo!=hi)
		{
			ll mid = (lo+hi+1)/2;
			if (mid*(mid+1)/2 <= d) lo = mid;
			else hi = mid-1;
		}
		ll left = d - (lo)*(lo+1)/2, sum = pss[lo];
		ll ret = sum*(psx[min(n, left)]);
		//show2(lo, left);
		while (lo>0 && left < n)
		{
			left+=lo;
			sum -= s[lo];
			ret = max(ret, sum*(psx[min(n, left)]));
			lo--;
		}
		print(ret, '\n');
	}
	
	return 0;
}
