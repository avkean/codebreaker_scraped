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

// General
struct rec
{
	ll x1, y1, x2, y2;
	rec(ll a = 0, ll b = 0, ll c = 0, ll d = 0) {x1 = a, y1 = b, x2 = c, y2 = d;}
	void reverse()
	{
		swap(x1, x2);
		swap(y1, y2);
	}
};


ll n, r, c;
vector<rec> recs;
unordered_map<ll, set<pii> > xx, yy; 

// UFDS

ll par[2000005], siz[2000005];

ll find(ll x)
{
	if (x==par[x]) return x;
	else return par[x] = find(par[x]);
}

void unite(ll x, ll y)
{
	x = find(x); y = find(y);
	if (x==y) return;
	if (siz[x] > siz[y]) swap(x, y);
	siz[y] += siz[x];
	par[x] = y;
}

int main()
{
	input3(n,r, c);
	recs.resize(n);
	for (ll i=0; i<n+2; ++i) par[i] = i, siz[i] =1;
	for (ll i=0; i<n; ++i)
	{
		input4(recs[i].x1, recs[i].y1, recs[i].x2, recs[i].y2);
		xx[recs[i].x2].insert(mp(mp(recs[i].y1, recs[i].y2), i));
		yy[recs[i].y2].insert(mp(mp(recs[i].x1, recs[i].x2), i));
		if (recs[i].x1 == 1) unite(i, n);
		if (recs[i].x2 == r) unite(i, n+1);
	}
	for (ll i=0; i<n; ++i)
	{
		// Vertical
		ll x1  = recs[i].x1, x2 = recs[i].x2, y1 = recs[i].y1, y2 = recs[i].y2;
		set<pii> & up = xx[x1-1];
		auto it = up.ub(mp(mp(y1, LLONG_MAX),  LLONG_MAX));
		if (it!=up.begin()) --it;
		while (it!=up.end())
		{
			if ((*it).f.s  < y1) {it++; continue;}
			if ((*it).f.f  > y2) break;
			unite((*it).s, i);
			it++;
		}
		// Horizontal
		set<pii> & le = yy[y1-1];
		it = le.ub(mp(mp(x1, LLONG_MAX),  LLONG_MAX));
		if (it!=le.begin()) --it;
		while (it!=le.end())
		{
			if ((*it).f.s  < x1) {it++; continue;}
			if ((*it).f.f  > x2) break;
			unite((*it).s, i);
			it++;
		}
		
	}
	if (find(n) == find(n+1)) printf("No\n");
	else printf("Yes\n");
	return 0;
}

