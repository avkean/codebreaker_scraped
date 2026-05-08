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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll ans = 0, n , q, l, r, t, lmax, rmin;
ll a[200005];
set<pii> range;

struct node{

	#define sum(x) (ll(x)*ll(x+1))/2LL
    ll s, e, m; 
    ll v, up, down;
    ll lazy; 
    node *l, *r; 
	node (ll S, ll E)
	{ 
       s = S, e = E, m = (s+e)/2;
       v = lazy = up = down = 0;
       if(s != e && l==nullptr)
       {
           l = new node(s, m); 
           r = new node(m+1, e); 
       }
 
    }
	void propogate()
	{
       if (lazy==0) return; 
       v += lazy*(e-s+1);
       up += sum(e-s+1)*lazy;
       down += sum(e-s+1)*lazy;
       if (s != e){ 
           l->lazy+=lazy;
           r->lazy+=lazy;
       }
       lazy=0; 
    }
	void update(ll S, ll E, ll V)
	{ 
	   if ( S > E) return;
	   propogate();
       if(s==S && e==E) lazy += V; 
       else{ 
           if(E <= m) l->update(S, E, V); 
           else if (m < S) r->update(S, E, V); 
           else l->update(S, m, V),r->update(m+1, E, V);
           l->propogate(),r->propogate();
           v = l->v + r->v;
           up = l->up + r->up + (r->v)*(l->e - l->s + 1);
           down = l->v*(r->e - r->s + 1) + l->down + r->down;
       }
    }
    ll query_v(ll S, ll E)
	{
	   if ( S > E) return 0;
       propogate(); 
       if(s == S && e == E) return v;
       if(E <= m) return l->query_v(S, E); 
       else if(S >= m+1) return r->query_v(S, E); 
       else return l->query_v(S, m) + r->query_v(m+1, E);
   }
    ll query_up(ll S, ll E)
	{
	   if ( S > E) return 0;
       propogate(); 
       if(s == S && e == E) return up;
       if(E <= m) return l->query_up(S, E); 
       else if(S >= m+1) return r->query_up(S, E); 
       else return l->query_up(S, m) + (m -S + 1)*r->query_v(m+1, E) + r->query_up(m+1, E);
   }
    ll query_down(ll S, ll E)
	{
	   if ( S > E) return 0;
       propogate(); 
       if(s == S && e == E) return down;
       if(E <= m) return l->query_down(S, E); 
       else if(S >= m+1) return r->query_down(S, E); 
       else return l->query_down(S, m) + (E - m)*l->query_v(S, m) + r->query_down(m+1, E);
   }


} *root;
 
void upd(ll l, ll r, ll v)
{
	//show3(l, r, v);
	if (r < l || v==0) return;
	if (l < rmin && r > lmax) 
	{
		upd(l, lmax, v);
		upd(rmin, r, v);
	}
	else if (r < rmin)
	{
		ll lo = l + n/2, hi = r + n/2;
		ans += v*(root->query_down(rmin, hi) - root->query_down(rmin, lo-1));
		root->update(l, r, v);
		
	}
	else
	{
		ll lo = l - n/2, hi = r - n/2;
		//show2(lo, hi);
		ans += v*(root->query_up(lo, lmax) - root->query_up(hi + 1, lmax));
		root->update(l, r, v);
	}
}



int main()
{
	input2(n, q);
	root = new node(1, n);
	if (n%2) lmax = n/2, rmin = n/2+2;
	else lmax = n/2, rmin = n/2+1;
	for (ll i=1; i<=n; ++i) 
	{
		input(a[i]); a[i] = !a[i];
		range.insert(mp(mp(i, i), a[i]));
		upd(i, i, a[i]);
	}
	print(ans, '\n');
	while (q--)
	{
		vector<pii> add;
		input3(l, r, t); t = !t;
		auto it = --range.ub(mp(mp(l, LLONG_MAX), LLONG_MAX));
		while (it!=range.end() && it->f.f <= r)
		{
			ll x = it->f.f, y = it->f.s, tt = it->s;
			it = range.erase(it);
			if (x < l)  add.pb(mp(mp(x, l-1), tt)), x = l;
			if (y > r) add.pb(mp(mp(r+1, y), tt)), y = r;
			upd(x, y, t - tt);
			//show(ans);
		}
		for (pii u: add) range.insert(u);
		range.insert(mp(mp(l, r), t));
		//for (pii u: range) show2(u.f.f, u.f.s);
		print(ans, '\n');
	}
	return 0;
}
