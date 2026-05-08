#include <bits/stdc++.h>
//#include "bits_stdc++.h"
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
#define f first
//#define s second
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
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

// Segment (Implicit) Treap
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

struct treap
{
	ull priority;
	ll val = 0, lazy = 0, maxx = 0, cnt = 1;
	treap * p = nullptr, *l= nullptr, *r = nullptr;
	treap()
	{
		p = l = r = nullptr;
		val = 0, lazy = 0, maxx = 0, cnt = 1;
		priority = rng();
	}
}*root = nullptr;


// General
ll n, q, t, x, y;;
vector<ll> adj[300005];
ll p[300005], s[300005];
treap * in[300005], *out[300005];

void propogate(treap * node)
{
	if (!node) return;
	if (node->lazy!=0)
	{
		node->val += node->lazy;
		node->maxx +=  node->lazy;
		if (node->l) node->l->lazy += node->lazy;
		if (node->r) node->r->lazy += node->lazy;
		node->lazy = 0;
	}
}


ll get_count(treap * node)
{
	if (!node) return 0;
	return node->cnt;
}

ll get_max(treap * node)
{
	if (!node) return 0;
	propogate(node);
	return node->maxx;
}


ll get_key(treap *node)
{
	ll now = get_count(node->l);
	while (node->p) 
	{
		if (node->p->r == node) 
		{
			now += get_count(node->p->l);
			now++;
		}
		node = node->p;
	}
	return now;
}

ll get_val(treap * node, ll key, ll shift = 0)
{
	propogate(node);
	ll now = get_count(node->l) + shift;
	if (now == key) return node->val;
	else if (now < key) return get_val(node->r, key, now + 1);
	else return get_val(node->l, key,  shift);
}

void make_root(treap * node)
{
	if (!node) return;
	node->p = nullptr;
	if (node->l) node->l-> p  = node;
	if (node->r) node->r-> p  = node;
	node->cnt = 1 + get_count(node->l) + get_count(node->r);
	node->maxx = max(node->val, max(get_max(node->l), get_max(node->r)));

}

void split(treap * node, treap* &lptr, treap * & rptr, ll key, ll shift = 0)
{
	if (!node) {lptr = rptr = nullptr; return;}
	propogate(node);
	ll now = get_count(node->l) + shift;
	if (now >= key) 
	{
		rptr = node;
		split(node->l, lptr, node->l, key, shift);
	}
	else
	{
		lptr = node;
		split(node->r, node->r, rptr, key, now+1);
	}
	make_root(node);
}

void unite(treap* & node, treap* lptr, treap * rptr)
{
	
	propogate(lptr);
	propogate(rptr);
	if (!lptr) {node = rptr; return;}
	if (!rptr) {node = lptr; return;}
	//show(1);
	if (lptr->priority > rptr->priority)
	{
		//show(2);
		node = lptr;
		unite(lptr->r, lptr->r, rptr);
		
	}
	else
	{
		//show(3);
		node = rptr;
		unite(rptr->l, lptr, rptr->l);
	}
	//show(1);
	make_root(node);
}

void insert(treap * node, ll key)
{
	treap * temp1 = nullptr, *temp2 = nullptr;
	split(root, temp1, temp2, key);
	unite(root, temp1, node);
	unite(root, root, temp2);
}

treap *  del(ll a, ll b)
{
	treap * temp1  = nullptr, *temp2 = nullptr, *temp3 =nullptr;
	split(root, temp2, temp3, b+1);
	split(temp2, temp1, temp2, a);
	unite(root, temp1, temp3);
	return temp2;
}

void update(ll a, ll b, ll delta)
{
	treap * temp1  = nullptr , *temp2 = nullptr , *temp3 = nullptr;
	//show(1);
	split(root, temp2, temp3, b+1);
	//show(1);
	split(temp2, temp1, temp2, a);
	//show(1);
	temp2->lazy += delta;
	//show(1);
	unite(root, temp1, temp2);
	//show(1);
	unite(root, root, temp3);
	//show(1);
}

void dfs(ll x)
{
	in[x] = new treap();
	unite(root, root, in[x]);
	for (ll u: adj[x]) dfs(u);
	out[x] = new treap();
	unite(root, root, out[x]);
}





int main()
{
	input2(n, q);
	//show(1);
	for (ll i=0; i<n; ++i) input(p[i]);
	//show(1);
	for (ll i=0; i<n; ++i) {input(s[i]); adj[min(n, i + s[i])].pb(i);}
	//show(1);
	in[n] = root;
	dfs(n);
	//show(1);
	for (ll i=0; i<n; ++i) {update(get_key(in[i]), get_key(out[i]), p[i]);}
	//show("done");
	print(get_max(root), '\n');
	while (q--)
	{
		//show(q);
		input3(t, x, y);
		x--;
		if (t==1)
		{
			update(get_key(in[x]), get_key(out[x]), y - p[x]);
			p[x] = y;
		}
		else
		{
			treap *  newpar = in[min(n, x + y)], *oldpar = in[min(n, x + s[x])];
			treap * now = del(get_key(in[x]), get_key(out[x]));
			ll delta = get_val(root, get_key(newpar)) - get_val(root, get_key(oldpar));
			now->lazy += delta;
			s[x] = y;
			insert(now, get_key(newpar) +1);
		}
		print(get_max(root), '\n');
	}
	return 0;
}

