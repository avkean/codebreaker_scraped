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
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll par[2000005], siz[2000005];
string rep[2000005];

ll find(ll x)
{
	if (x==par[x]) return x;
	else return par[x] = find(par[x]);
}

void unite(ll x, ll y)
{
	x = find(x); y = find(y);
	if (x==y) return;
	string newrep;
	if (rep[x]=="-1" && rep[y]=="-1") newrep = "-1";
	else if (rep[x]=="-1") newrep = rep[y];
	else if (rep[y]=="-1") newrep = rep[x];
	else
	{
		if (rep[x]!=rep[y]) {printf("NE\n"); exit(0);}
		newrep = rep[x];
	}
	if (siz[x] > siz[y]) swap(x, y);
	siz[y] += siz[x];
	par[x] = y;
	rep[y] = newrep;
}

int main()
{
	ll n;
	input(n);
	string a[n], b[n];
	ll cnt = 0;
	unordered_map<string, ll> hh;
	for (ll i=0; i<n;++i) 
	{
		cin >> a[i];
		if (!isdigit(a[i][0]) && hh.find(a[i])==hh.end())hh[a[i]] = cnt++;
	}
	for (ll i=0; i<n;++i) 
	{
		cin >> b[i];
		if (!isdigit(b[i][0]) && hh.find(b[i])==hh.end()) hh[b[i]] = cnt++;
	}
	for (ll i=0; i<cnt; ++i) par[i] = i, siz[i] = 1, rep[i] = "-1";
	for (ll i=0; i<n; ++i)
	{
		if (isdigit(a[i][0]) && isdigit(b[i][0]))
		{
			if (a[i]!=b[i]) {printf("NE\n"); exit(0);}
		}
		else if (isdigit(b[i][0]))
		{
			ll x = find(hh[a[i]]);
			if (rep[x]!="-1" && rep[x]!=b[i]) {printf("NE\n"); exit(0);}
			rep[x] = b[i];
		}
		else if (isdigit(a[i][0]))
		{
			ll x = find(hh[b[i]]);
			if (rep[x]!="-1" && rep[x]!=a[i]) {printf("NE\n"); exit(0);}
			rep[x] = a[i];
		}
		else
		{
			unite(hh[b[i]], hh[a[i]]);
		}
	}
	printf("DA\n");
	return 0;
}

