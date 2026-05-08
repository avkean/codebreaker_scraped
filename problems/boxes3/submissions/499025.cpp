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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;
ll const INF = 1e13;


struct node{

    int s, e, m; 
    ll val, idx; 
    ll lazy; 
    ll active;
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2;
       val = INF, idx = s; active = (e-s+1);
       lazy = 0; 
	   if (s!=e)
	   {
		   l = new node(s, m);
		   r = new node(m+1, e);
	   }
    }
 
	void propogate()
	{	
       if (lazy==0) return; 
       val = lazy;
       if (s != e){ 
           if (l->active) l->lazy=lazy;
           if (r->active) r->lazy=lazy;
       }
       lazy=0; 
    }
	void update(int S, int E, ll V)
	{ 
	   if (S > e || E < s) return;
	   if (!active) return; 
	   propogate();
       if(s==S && e==E) lazy = V; 
       else{ 
           if(E <= m) l->update(S, E, V); 
           else if (m < S) r->update(S, E, V); 
           else l->update(S, m, V),r->update(m+1, E, V);
           l->propogate(),r->propogate();
           if (l->val < r->val) val = l->val, idx = l->idx;
           else val = r->val, idx = r->idx;
       }
    }
	pi query(int S, int E)
	{
	   if (!active || S > e || E < s) return mp(INF, -1);
       propogate(); 
       if(s == S && e == E) return mp(val, idx); 
       if(E <= m) return l->query(S, E); 
       else if(S >= m+1) return r->query(S, E); 
       else return min(l->query(S, m), r->query(m+1, E)); 
   }
   
   void deactivate(ll x)
   {
	   if (!active || x > e || x < s) return;
	   active--;
	   propogate();
	   if (!active) {lazy = active= 0, val = INF; return ;}
	   else if (x <= m) l->deactivate(x);
	   else r-> deactivate(x);
	   l->propogate(); r->propogate();
	   if (l->val < r->val) val = l->val, idx = l->idx;
       else val = r->val, idx = r->idx;
   }

} *root;
 
ll l[200005], r[200005], s[200005];

int main()
{
	ll n,q, ans = 0;
	input2(n,q);
	vector<ll> dis;
	for (ll i=0; i<q; ++i)
	{
		input3(l[i], r[i], s[i]);
		dis.pb(l[i]); dis.pb(r[i]+1); 
	}
	discretize(dis);
	root =  new node(0, dis.size());
	for (ll i=0; i<q;++i)
	{
		l[i] =  lb(all(dis), l[i])-dis.begin();
		r[i] = ub(all(dis), r[i])-dis.begin()-1;
		//show2(l[i], r[i]);
		while (true)
		{
			pi ret  = root->query(l[i], r[i]);
			if (ret.f <= s[i]) root->deactivate(ret.s);
			else break;
		}
		root->update(l[i], r[i], s[i]);
	}
	for (ll i=0; i<dis.size()-1; ++i)
	{
		//show2(dis[i], dis[i+1]);
		ll ret = root->query(i, i).f;
		//show(ret);
		if (ret!=-1 && ret!=INF) ans += (dis[i+1]-dis[i]);
	}
	print(ans, '\n');
	return 0;
}
