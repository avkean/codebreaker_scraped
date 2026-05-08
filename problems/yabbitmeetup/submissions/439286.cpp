#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, srb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> piii;
typedef pair<pi, pi> pii;

// General
ll const INF = 1e9;
ll n, y, p,v;
ll c[1000005];
ll ans[1000005];

// CHT in Segment Tree
struct line
{
	ll first, second;
	line(ll a, ll b)
	{
		first = a, second = b;
	}
};
vector<line> tree[1000005];
ll pt[1000005] = {0};

ll fx(line eq , ll x)
{
	return eq.first*x + eq.second;
}
 
// min convex hull
ll query(ll ind, ll x)
{
	vector<line> & ch = tree[ind];
	while (pt[ind]+1<ch.size() && fx(ch[pt[ind]], x)>fx(ch[pt[ind]+1],x))
	{
		pt[ind]++;
	}
	return fx(ch[pt[ind]], x);
}
 
long double intersect(line& a, line& b)
{
	return (long double) (b.second-a.second)/(a.first-b.first);
}
 
void update(ll ind, line& eq)
{
	vector<line> & ch = tree[ind];
	// This deal with edges case with same gradient inserted
	while (!ch.empty()&&ch.back().first==eq.first)
	{
		if (ch.back().second>eq.second){ch.pop_back();}
		else return;
	}
	while (ch.size()>1 && intersect(ch[ch.size()-1], eq) <=intersect(ch[ch.size()-2], eq))
	{
		ch.pop_back();
	}
	ch.push_back(eq);
}

void up(ll ind, line eq)
{
	update(ind+y, eq);
	for (ll i=ind+y; i>1; i>>=1) update(i>>1, eq);
}
ll que(ll l, ll r, ll x)
{
	ll ret = LLONG_MAX;
	for (l+=y, r+=y; l<r; l>>=1, r>>=1)
	{
		if (l&1) ret  = min(ret, query(l++, x));
		if (r&1) ret = min(ret, query(--r, x));
	}
	return ret;
}
// Tree DFS

vector<pi> adj[1000005];
ll counter[1000005], dp[1000005], dist[1000005], in[1000005], out[10000005];
ll label = -1;

void dfs(ll to)
{
	in[to] = INF, out[to] = -INF;
	dp[to] = 0;
	counter[to] = (to>n);
	if (to>n) {in[to] =  out[to]= ++label;}
	for (pi u: adj[to])
	{
		dist[u.f] = dist[to]+u.s;
		dfs(u.f);
		dp[to]+= dp[u.f] + counter[u.f]*u.s;
		counter[to] += counter[u.f];
		in[to] = min(in[to], in[u.f]);
		out[to] = max(out[to], out[u.f]);
	}
}
bool sorty(ll a, ll b)
{
	return dist[a+n+1] > dist[b+n+1];
}

bool sortw(ll a, ll b)
{
	return counter[a+1]<counter[b+1];
}
int main()
{
	input2(n,y);
	input2(p, v);
	for (ll i=2; i<=n+y; ++i)
	{
		input2(p, v);
		adj[p].pb(mp(i, v));
	}
	for (ll i=0; i<y; ++i) input(c[i]);
	dist[1] = 0;
	dfs(1);
	
	//for (ll i=1; i<=n+y; ++i) {show3(dist[i], dp[i], counter[i]); show2(in[i], out[i]);}
	vector<ll> process(y);
	for (ll i=0; i<y; ++i) process[i] = i;
	sort(process.begin(), process.end(), sorty);
	for (ll i=0; i<y; ++i)
	{
		ll idx = process[i];
		//show(idx+n+1);
		up(in[n+1+idx], line(dist[n+1+idx], c[idx]));
		//show2(dist[n+1+idx], c[idx]);
	}
	process.resize(n);
	for (ll i=0; i<n; ++i) process[i] = i;
	sort(process.begin(), process.end(), sortw);
	for (ll i=0; i<n; ++i)
	{
		ll idx = process[i];
		//show(idx);
		ans[idx+1] = que(in[idx+1], out[idx+1]+1, counter[idx+1]) - counter[idx+1]*dist[idx+1] + dp[idx+1];
		//show(que(in[idx+1], out[idx+1], counter[idx+1]));
		//show(dp[idx+1]);
	}
	for (ll i=1; i<=n; ++i) print(ans[i], ' ');
	
	
	return 0;
}