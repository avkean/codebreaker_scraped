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

struct BIT
{
	vector<ll> fenwick;
	ll cap;
	BIT(ll _size = 0) {cap = _size; fenwick.assign(_size+5, 0);}
	ll ps(ll i)
	{
		if(i==0) return 0;
		ll sum=0;
		while (i>0)
		{
			sum+=fenwick[i];
			i-=i&(-i);
		}
		return sum;
	}
	void update(ll i, ll v)
	{
		while (i<cap+5)
		{
			fenwick[i]+=v;
			i+=i&(-i);
		}
	}
}pss[200005];

ll n, q, a, b, c, d, prime[200005], t[200005];
vector<ll> primediv[200005];
unordered_map<ll, set<ll> > occ[200005];

void add(ll div, ll idx, ll x)
{
	if (occ[div][x].size()) pss[div].update(*occ[div][x].begin(), -1);
	occ[div][x].insert(idx/div);
	pss[div].update(*occ[div][x].begin(), 1);
}

void del(ll div, ll idx, ll x)
{
	pss[div].update(*occ[div][x].begin(), -1);
	occ[div][x].erase(idx/div);
	if (occ[div][x].size()) pss[div].update(*occ[div][x].begin(), 1);
}
int main()
{
	input2(n, q);
	for (ll i=1; i<=n; ++i) input(t[i]);
	fill(prime, prime+n+1, 1);
	for (ll i=2; i<=n; ++i)for (ll j = 2*i; j<=n; j+=i) prime[j] = 0;
	for (ll i=2; i<=n; ++i)
	{
		if (!prime[i]) continue;
		pss[i] = BIT(n/i);
		for (ll j=i; j<=n; j+=i) primediv[j].pb(i);
	}
	for (ll i=1; i<=n; ++i) for (ll u: primediv[i]) add(u, i, t[i]);
	while (q--)
	{
		input4(a, b, c, d);
		for (ll u: primediv[a]) del(u, a, t[a]);
		t[a] = b;
		for (ll u: primediv[a]) add(u, a, t[a]);
		ll ans = LLONG_MIN;
		for (ll u: primediv[c])  ans = max(ans, pss[u].ps(min(d, n/u)));
		print(ans, '\n');
	}
	
	
	return 0;
}

