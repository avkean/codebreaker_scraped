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
ll n;
ll arr[1000005], another[1000005];
ll counter[1000005];
bool can(ll num)
{
	for (ll i=1; i<=n; ++i) counter[i] = 0, another[i] = arr[i] - max(0LL, num - max(i, n-i+1) + 1);
	for (ll i= min(num, n-1); i>=1; --i) counter[min(i, n-i)]++;
	if (n%2 && another[(n+1)/2] > 0) return 0;
	ll left = (n)/2;
	ll right = n - left + 1;
	ll l = 0, r =0, canuse = 0;
	for (ll i=n/2; i>=1; --i)
	{
		canuse += counter[i];
		if (canuse < max(0LL, another[right]-r)  +max(0LL,  another[left]-l)) return 0;
		canuse-=max(0LL, another[right]-r)  +max(0LL,  another[left]-l);
		l += max(0LL, another[left]-l);
		r += max(0LL, another[right]-r);
		left--; right++;
	}
	return 1;
	
	
	
}
int main()
{
	input(n);
	for (ll i=1; i<=n; ++i) input(arr[i]);
	ll lo = 0, hi = 1e9+n;
	while (lo!=hi)
	{
		ll mid = (lo+hi)/2;
		if (can(mid)) hi = mid;
		else lo = mid+1;
	}
	print(lo, '\n');
	return 0;
}
