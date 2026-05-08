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

ll n, l;
ll a[1000005], b[1000005], cnt[1000005], conv[1000005];
bool done[1000005], fre[1000005];
vector<ll> ans;

void tc(ll now)
{
	while (a[now]!=-1)
	{
		//show(now);
		if (done[b[a[now]]]) break;
		done[b[a[now]]] = 1;
		now = b[a[now]];
	}
}
int main()
{
	input2(n ,l);
	for (ll i=0; i<n; ++i) {input(a[i]); fre[i] = 1; done[i] = cnt[i] = 0; }
	for (ll i=0; i<l; ++i) {input(b[i]); fre[b[i]] = 0;conv[b[i]] = i;}
	for (ll i=0; i<n; ++i) if (a[i]!=-1) cnt[b[a[i]]]++;
	for (ll i=0; i<n; ++i)
	{
		if (!fre[i] || done[i]) continue;
		done[i] = 1;
		ll now = i;
		tc(now);
		
	}
	for (ll i=0; i<n; ++i) if (!done[i] && cnt[i]==0) {done[i] = 1; ans.pb(conv[i]); tc(i);}
	for (ll i=0; i<n; ++i) if (!done[i]) {done[i] = 1, ans.pb(conv[i]); tc(i);} // loop
	sort(all(ans));
	print(ll(ans.size()), '\n');
	for (ll u: ans) print(u, '\n');
	
	return 0;
}
