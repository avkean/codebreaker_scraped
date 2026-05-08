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
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll n, q, p[200005], x, y, pp[250005], t, depth[250000], dist[250000],  label = -1;
vector<ll> adj[250000];
ll k, maxr;
vector<vector<pi > >rmq;
ll fa[250000];
vector<pi> arr;

int lg(unsigned long long i) {
    return i ? __builtin_clzll(1) - __builtin_clzll(i) : -1;
}


void dfs(ll p = -1, ll node = 1) // euler path
{
	label++;
	fa[node] = label;
	arr.pb(mp(depth[node], node));
	for (ll u: adj[node])
	{
		if (u==p) continue;
		depth[u] = depth[node]+1;
		dist[u] = dist[node] + 1;
		dfs(node, u);
		label++;
		arr.pb(mp(depth[node], node));
	}

}


void initrmq()
{
	maxr = arr.size();
	k = lg(maxr);
	rmq.assign(k+5, vector<pi> (maxr));
	rmq[0] = arr;
	for (ll i=1; i<=k; ++i)
	{
		for (ll j=0; j+ (1<<i) < maxr; ++j)
		{
			if (rmq[i-1][j].f < rmq[i-1][j + (1 << (i - 1))].f)
			{
				rmq[i][j] = rmq[i-1][j];
			}
			else
			{
				rmq[i][j] = rmq[i-1][j + (1 << (i - 1))];
			}
			
		}
	}
}

ll lca(ll node1, ll node2)
{
	ll l = fa[node1], r = fa[node2];
	if (l>r) swap(l,r);
	ll i = lg(r-l+1);
	if (rmq[i][l] < rmq[i][r - (1 << i) + 1])
	{
		return rmq[i][l].s;
	}
	else
	{
		return rmq[i][r - (1 << i) + 1].s;
	}
}

ll sp(ll x, ll y) { return depth[x] + depth[y] - 2*depth[lca(x, y)];}

struct seg
{
	ll s, e;
	seg(ll _s = -1, ll _e = -1) {s = _s, e = _e;}
	seg extend(ll x)
	{
		if (s== -1 || e==-1 || x==-1) return seg(-1, -1);
		if (sp(x, e) == sp(x,s) + sp(s, e)) return seg(x, e);
		if (sp(s, x) == sp(s, e) + sp(e, x)) return seg(s, x);
		if (sp(s, e) == sp(s,x) + sp(x, e)) return seg(s, e);
		return seg(-1, -1);
	}
	seg operator + (const seg & other) 
	{
		if (s == -2 && e==-2) return other;
		if (other.s == -2 && other.e==-2) return *this;
		return ((*this).extend(other.s)).extend(other.e);
	}
	bool die() {return (s==-1 && e==-1);}
};


struct node {
    int s, e, m; 
    seg v;
    node * l, * r; 
    node(int S, int E) 
    { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
            v = l->v + r->v;
        }
        else {v = seg(pp[s], pp[s]);}
        //show4(s, e, v.s, v.e)
    }
    void update(int X) 
    { 
        if (s == e) v = seg(pp[s], pp[s]);
        else { 
            if (X <= m) l -> update(X); 
            else r -> update(X); 
            v = l->v + r->v;
            //show4(s, e, v.s, v.e);
        }
    }
    ll query(seg pref = seg(-2, -2)) 
    {
		//show2(s ,e);
		if (s==e) return s;
		if (!(pref + l->v).die()) return r->query(pref + l->v);
		return l->query(pref);
    }
}* root;





int main()
{
	input(n);
	for (ll i=1; i<=n; ++i) {input(p[i]); pp[p[i]] = i;}
	pp[n] = -2;
	for (ll i=2; i<=n; ++i) {input(x); adj[x].pb(i);}
	depth[1] = 0; dist[1] = 0; 
	dfs();
	initrmq();
	root = new node(0, n);
	input(q);
	while (q--)
	{
		input(t);
		if (t==1)
		{
			input2(x, y);
			swap(pp[p[x]], pp[p[y]]);
			swap(p[x], p[y]);
			root->update(p[x]); root->update(p[y]);
		}
		else
		{
			print(root->query(), '\n');
		}
	}
	return 0;
}

