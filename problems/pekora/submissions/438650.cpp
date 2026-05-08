#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, srb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> piii;
typedef pair<pi, pi> pii;

void solve()
{
	ll n;
	input(n);
	ll arr[n+5], done[n+5];
	ll ans = 0;
	for (ll i=0; i<n+5; ++i) done[i] = 0;
	for (ll i=0; i<n; ++i) input(arr[i]);
	for (ll i=0; i<n; ++i)
	{
		//show(i);
		ans += max(0LL, arr[i]-done[i]);
		done[i+1] += max(0LL, done[i]-arr[i])+1;
		for (ll j=2; j<=arr[i] && j+i<n; ++j) done[i+j]++;
		//for (ll i=0; i<n; ++i) show(done[i]);
	}
	print(ans-1, '\n');
}
int main()
{
	ll t;
	input(t);
	while (t--) solve();
	return 0;
}

