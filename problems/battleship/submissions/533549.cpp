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

vector<bitset<192> > ans;
bitset<192> xx;

void seter(ll s = 0, ll e = (1<<19)-1, ll idx = 0, ll layer = 19)
{
	if (s>=e) return;
	ll m = (s+e)>>1;
	ans[m][idx] = 1;
	// use grey code to ensure that all prefix sum is distinct
	// g(n) = n^(n>>1)
	for (ll i=s; i<=m-1; ++i) ans[i]|=(bitset<192>((i-s+1)^(((i-s+1) >> 1))^(i-s)^(((i-s) >> 1))) << (idx+1));
	seter(s, m-1, idx + layer, layer - 1);
	seter(m+1, e, idx + layer, layer - 1);
}

ll geter(ll s = 0, ll e = (1<<19)-1, ll idx = 0, ll layer = 19)
{
	if (s==e) return s;
	ll m = (s+e)>>1;
	if (xx[idx]) return m;
	ll le = 0;
	for (ll i=idx + 1; i < idx + layer; ++i) le|=xx[i];
	if (le) return geter(s, m-1, idx + layer, layer- 1);
	else return geter(m+1, e, idx + layer, layer - 1);
	
}

vector<bitset<192> > init()
{
	ans.resize((1 << 19));
	seter();
	return ans;
	
}
int answer(bitset<192> XOR)
{
	xx = XOR;
	return geter();
}
