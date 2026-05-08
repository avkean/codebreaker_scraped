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
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
int query_min(int a,int b);
int query_max(int a,int b);
vector<int> guess(int n)
{
	vector<ll> perm(n);
	vector<int> ans(n);
	for (ll i=0; i<n; ++i) perm[i] = i;
	shuffle(all(perm), rng);
	ll x = query_min(perm[0], perm[1]);
	ll y = query_max(perm[0], perm[1]);
	ll z = query_min(perm[1], perm[2]);
	ll a = query_max(perm[1], perm[2]);
	if (z==x || z==y)
	{
		ans[perm[1]] = z; 
		if (x==z) swap(x,y);
		ans[perm[0]] = x;
		ans[perm[2]] = a;
	}
	else
	{
		swap(z,a);
		ans[perm[1]] = z;
		if (x==z) swap(x,y);
		ans[perm[0]] = x;
		ans[perm[2]] = a;
	}
	ll minn = n, maxx = -1;
	ll ind1 = -1, ind2 = -1;
	for (ll i=0; i<3; ++i) 
	{
		if (minn > ans[perm[i]]) minn = ans[perm[i]], ind1 = perm[i];
		if (maxx < ans[perm[i]]) maxx = ans[perm[i]], ind2 = perm[i];
	}
	for (ll i=3; i<n; ++i)
	{
		if (minn < n - maxx) // max
		{
			ll tem = query_max(ind1, perm[i]);
			if (tem == ans[ind1]) ans[perm[i]] = query_min(ind1, perm[i]);
			else ans[perm[i]] = tem;
		}
		else // min
		{
			ll tem = query_min(ind2, perm[i]);
			if (tem == ans[ind2]) ans[perm[i]] = query_max(ind2, perm[i]);
			else ans[perm[i]] = tem;
		}
		if (minn > ans[perm[i]]) minn = ans[perm[i]], ind1 = perm[i];
		if (maxx < ans[perm[i]]) maxx = ans[perm[i]], ind2 = perm[i];
	}
	return ans;
	
}

