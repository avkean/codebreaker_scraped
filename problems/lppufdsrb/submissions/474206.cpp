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
ll blksiz = 310;
struct que 
{
	ll l, r, s, ind;
	que(ll _s = 0, ll _l = 0, ll _r = 0, ll _ind = 0)
	{
		l = _l, s= _s, r = _r, ind = _ind;
	}
};

bool compare(que a, que b) { return a.r < b.r;}
ll n, m, q, s, l, r, counter;
pi edges[200005];
ll par[200005], siz[200005], ans[200005];
vector<que> queries[200005];
vector<ll> op;

void init()
{
	for (ll i=0; i<n; ++i) par[i] = i;
	fill(siz, siz+n, 1);
	op.clear();
}

ll find(ll x)
{
	while (par[x]!=x) x= par[x];
	return x;
}

void unite(ll x, ll y)
{
	//show2(x,y);
	x = find(x), y = find(y);
	if (x==y) return;
	if (siz[x] > siz[y]) swap(x,y); // only union by rank work
	//show2(x,y);
	op.pb(x);
	counter++;
	siz[y]+=siz[x];
	par[x] = par[y];
	//show(siz[y]);
}

void rollback(ll x)
{
	//show(x);
	while (op.size() && x--) 
	{
		//show(op.back());
		ll now = op.back();
		op.pop_back();
		siz[par[now]] -= siz[now];
		par[now]= now;
	}
}


int main()
{
	input2(n, m);
	for (ll i=0; i<m; ++i) input2(edges[i].f,edges[i].s);
	input(q);
	for (ll i=0; i<q; ++i)
	{
		input3(s, l, r);
		ll blk = l/blksiz;
		queries[blk].pb(que(s, l, r, i));
	}
	for (ll i=0; i<=m/blksiz ; ++i)
	{
		if (queries[i].empty()) continue;
		init();
		sort(queries[i].begin(), queries[i].end(), compare);
		ll right = min(m-1, (i+1)*blksiz-1);
		//show(right);
		for (que x: queries[i])
		{
			//show3(x.l, x.r, x.ind);
			while (right < x.r) {right++; unite(edges[right].f,edges[right].s);}
			counter = 0;
			for (ll j=x.l; j<=min(x.r, (i+1)*blksiz-1); ++j) {unite(edges[j].f, edges[j].s);}
			ans[x.ind] = siz[find(x.s)];
			rollback(counter);
		}
	}
	for (ll i=0; i<q; ++i) print(ans[i], '\n');
	return 0;
}
