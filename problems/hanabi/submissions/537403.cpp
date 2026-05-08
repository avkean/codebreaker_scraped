#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <valarray>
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
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll arr[100005], vis[100005], last[100005];

int main()
{
	ll n, r;
	cin >> n >> r;
	fill(vis, vis+n+1, 0);
	fill(last, last+n+1, 0);
	for (ll i=0; i<n; ++i) cin >> arr[i];
	for (ll i=n-1; i>=0; --i) if (!vis[arr[i]]) last[i] = 1, vis[arr[i]] = 1;
	ll lo = 0, hi = n;
	while (lo!=hi)
	{
		ll mid = (lo+hi) >> 1;
		//mid = 3;
		fill(vis, vis+r+1, 0);
		ordered_set ss;
		for (ll i=n-1; i>=0; --i)
		{
			if (r - arr[i] -(ss.size() - ss.order_of_key(arr[i])) >= mid) continue;
			vis[arr[i]] = 1;
			ss.insert(arr[i]);
		}
		//for (ll i=1; i<=r; ++i) cout << vis[i] << endl;
		if (*min_element(vis+1, vis+r+1)) hi = mid;
		else lo = mid+1;
		//cout << lo << ' ' << hi << endl;
		//break;
	}
	cout << lo << endl;

	return 0;
}