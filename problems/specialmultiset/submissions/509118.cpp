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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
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

ll const mod = 998244353;

struct rqset
{
	set<pi> ss;
	rqset(ll l, ll r) 
	{
		ss.insert(mp(l, r));
	}
	vector<pi> erase(ll l, ll r)
	{
		vector<pi> del, add;
		auto it = ss.ub(mp(l, -1));
		if (it!=ss.begin()) --it;
		while (it!=ss.end() && it->f <= r)
		{
			if (it->s >= l)
			{
				del.pb(mp( max(l, it->f) ,min(it->s, r)));
				if (it->f < max(l, it->f)) add.pb(mp(it->f, max(l, it->f)-1));
				if (min(it->s, r) < it->s) add.pb(mp(min(it->s, r) + 1, it->s));
				it = ss.erase(it);
			}
			else it++;
		}
		for (pi u: add) ss.insert(u);
		return del;
		
	}
}*range[200005];

struct node{

    int s, e, m; 
    ll val;
    ll a, b;
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2;
       val=  b = 0; a =1;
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
       create();
       val = ((val*a)%mod + b*(e-s+1)%mod)%mod;
       if (s != e){ 
           l->a = (l->a * a)%mod; l->b =  (l->b *a)%mod;
           l->b  = (l-> b +  b)%mod; 
           r->a = (r->a * a)%mod; r->b = (r->b *a)%mod;
           r->b  = (r-> b +  b)%mod; 
       }
       a = 1; b = 0;
    }
	void update(int S, int E, ll A, ll B)
	{ 
	   propogate();
       if(s==S && e==E) {a = (a*A)%mod;  b = (b*A)%mod; b = (b+B)%mod;}
       else{ 
           create();
           if(E <= m) l->update(S, E, A, B); 
           else if (m < S) r->update(S, E, A, B); 
           else l->update(S, m, A, B),r->update(m+1, E, A, B);
           l->propogate(),r->propogate();
		   val = (l->val +  r->val)%mod;
          
       }
    }
	ll query(int S, int E)
	{

       propogate(); 
       if(s == S && e == E) return val;
       create();
       if(E <= m) return l->query(S, E); 
       else if(S >= m+1) return r->query(S, E); 
       else return (l->query(S, m) + r->query(m+1, E))%mod;
   }

} *root;
 

int main()
{
	ll n, q, t, l, r, v;
	input2(n, q);
	root = new node(1, n);
	for (ll i=1; i<=q; ++i) range[i] = new rqset(1,n);
	for (ll i=0; i<q; ++i)
	{
		//show(i);
		input3(t, l, r);
		if (t==1)
		{
			input(v);
			vector<pi> del = range[v]->erase(l, r);
			root->update(l, r, 1, 1);
			ll now = l;
			for (pi u: del)
			{
				//show2(u.f, u.s);
				if (now <= u.f-1) {root->update(now, u.f-1, 1, -1); root->update(now, u.f-1, 2, 0); }
				now = u.s+1;
			}
			if (now <= r) {root->update(now, r, 1, -1); root->update(now, r, 2, 0); }
		}
		else
		{
			print(root->query(l, r), '\n');
		}
		//print(root->val, '\n');
	}
	

	return 0;
}

