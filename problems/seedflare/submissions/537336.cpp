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


int SeedFlare(std::vector<int> &v);

int query_max(vector<int> inp)
{
	if (inp.size()==2)
	{
		if (SeedFlare(inp) > 0) return inp[0];
		else return inp[1];
	}
	vector<int> arr;
	if (inp.size()%3==1) {arr.pb(inp.back()); inp.pop_back();}
	if (inp.size()%3==2) inp.pb(inp[0]);
	for (ll i=0; i+2<inp.size(); i+=3)
	{
		arr.pb(inp[i]); arr.pb(inp[i+1]); arr.pb(inp[i+2]); 
		// either max or 0
		arr.pb(inp[i]); arr.pb(inp[i+1]); arr.pb(inp[i+2]); 
		// all max except when inp[i+1] is maximum
		arr.pb(inp[i+1]); arr.pb(inp[i]);
		// all max except when inp[i+1] is maximum and arr[i] < arr[i+2]
		arr.pb(inp[i+2]); arr.pb(inp[i+1]); arr.pb(inp[i]);
		// all max. yay!
	}
	return SeedFlare(arr);
}

std::vector<int> SortFlowers(int N)
{
	vector<int> leftover;
	for (int i=1; i<=N; ++i) leftover.pb(i);
	vector<int> ans;
	for (int i=0; i<N-1; ++i)
	{
		int v = query_max(leftover);
		ans.pb(v);
		leftover.erase(find(all(leftover), v));
	}
	ans.pb(leftover[0]);
	reverse(all(ans));
	return ans;
}
