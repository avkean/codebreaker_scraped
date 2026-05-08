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

int main()
{
	ll n;
	input(n);
	ll x[n];
	for (ll i=0; i<n; ++i) input(x[i]);
	vector<pi> one, ans;
	ll cur = n-1,  last =-1;
	for (ll i=n-1; i>=0; --i)
	{
		if (x[i]==0) continue;
		else if (x[i]==1)
		{
			one.pb(mp(cur, i));
			ans.pb(mp(cur--, i));
		}
		else if (x[i]==2)
		{
			if (one.empty()) {print(-1LL, '\n'); return 0;}
			ll now = one.back().f;
			one.pop_back();
			ans.pb(mp(now, i));
			last = i;
		}
		else
		{
			if (last==-1) 
			{
				if (one.empty()) {print(-1LL, '\n'); return 0;}
				last = one.back().s;
				one.pop_back();
			}
			ans.pb(mp(cur, last));
			ans.pb(mp(cur, i));
			cur--;
			last = i;
		}
	}
	print(ll(ans.size()), '\n');
	for (pi u: ans) printf("%lld %lld\n", u.f+1, u.s+1);
	return 0;
}