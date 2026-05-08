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
#define show4(x,y,z, a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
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

ll const INF = 1e14;

struct node{

    int s, e, m; 
    ll val; 
    ll lazy; 
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2;
       val = INF;
       lazy = 0; 
       l=r=nullptr;
 
    }
    void create()
    {
		if(s != e && l==nullptr)
       { 
           l = new node(s, m); 
           r = new node(m+1, e); 
       }
    }
 
	void propogate()
	{
       if (lazy==0) return; 
       create();
       val+=lazy; 
       if (s != e){ 
           l->lazy+=lazy;
           r->lazy+=lazy;
       }
       lazy=0; 
    }
	void update(int S, int E, ll V)
	{ 
	   if (S > E) return;
	   propogate();
       if(s==S && e==E) lazy += V; 
       else{ 
           create();
           if(E <= m) l->update(S, E, V); 
           else if (m < S) r->update(S, E, V); 
           else l->update(S, m, V),r->update(m+1, E, V);
           l->propogate(),r->propogate();
           val = min(l->val, r->val); 
       }
    }
	ll query(int S, int E)
	{
	   if (S > E) return INF;
       propogate(); 
       if(s == S && e == E) return val; 
       create();
       if(E <= m) return l->query(S, E); 
       else if(S >= m+1) return r->query(S, E); 
       else return min(l->query(S, m), r->query(m+1, E)); 
   }

} *root;
 


ll n, m, u, v, lab = -1;
ll dp[300005], in[300005], out[300005];
pii work[300005];
vector<ll> add[300005], adj[300005];
vector<pi> upd[300005], del[300005];

void precomp(ll x = 1,ll  p = -1)
{
	in[x] = lab  + 1;
	for (ll u: add[x])
	{
		lab++;
		//show(x);
		upd[work[u].f.f].pb(mp(lab, -INF + work[u].s));
		del[work[u].f.s].pb(mp(lab, INF));
	}
	for (ll u: adj[x]) if (p!=u) precomp(u, x);
	out[x] = lab;
	//show2(in[x], out[x]);
}

void dfs(ll x = 1, ll p = -1)
{
	//show(x);
	if (x==1)
	{
		dp[x] = 0;
		for (ll u: adj[x])
		{
			if (u==p) continue;
			dfs(u, x);
			dp[x] += dp[u]; 
		}
	}
	else
	{
		ll sum = 0;
		for (ll u: adj[x])
		{
			if (u==p) continue;
			dfs(u, x);
			sum += dp[u];
			root->update(in[u], out[u], -dp[u]);
		}       
		for (pi u: upd[x]) root->update(u.f , u.f, u.s);
		for (pi u: del[x]) root->update(u.f , u.f, u.s);                                 
		root->update(in[x], out[x], sum);
		dp[x] = root->query(in[x], out[x]);
	}
	//show(dp[x]);
}

int main()
{
	input2(n, m);
	for  (ll i=0; i<n-1; ++i)
	{
		input2(u, v);
		adj[u].pb(v);
		adj[v].pb(u);
	}
	for (ll i=0; i<m; ++i)
	{
		input3(work[i].f.f, work[i].f.s, work[i].s);
		add[work[i].f.f].pb(i);
	}
	precomp();
	root = new node(0, m-1);
	dfs();
	print(((dp[1]>=INF)?-1LL:dp[1]), '\n');
	return 0;
}