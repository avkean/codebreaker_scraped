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

ll x[1000005], y[1000005], p[1000005];
vector<pi> adde[2000005], dele[2000005], addo[2000005], delo[2000005];
vector<ll> diso, dise;


struct node{

    int s, e, m; 
    ll val,lazy; 
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E;
       if (s+e >=0) m = (s+e)/2;
       else m = (s+e-1)/2;
       val = lazy = 0;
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
    
	void update(int S, int E, ll V)
	{ 
       if(s==S && e==E) lazy += V;
       else{ 
           create();
           if(E <= m) l->update(S, E, V); 
           else if (m < S) r->update(S, E, V); 
           else l->update(S, m, V),r->update(m+1, E, V);
       }
       if (l && lazy==0) val = l->val + r->val;
       else val = ((lazy)?(e-s+1):0);
    }

} *root;
 


int main()
{
	ll n,ans = 0;
	input(n);
	for (ll i=0; i<n; ++i)  input3(x[i], y[i], p[i]);
	// up - (x[i], y[i]+p[i]) // left - (x[i]-p[i], y[i]) 
	// down - (x[i], y[i]-p[i]) //right - (x[i]+p[i], y[i])
	for (ll i=0; i<n; ++i) // coordinate compression
	{
		bool t = (x[i]%2 + y[i]%2+  p[i]%2)%2;
		ll xl = (x[i] - y[i] -p[i] - t)/2, xr = (x[i] - y[i] + p[i]-t)/2, yl = (x[i] + y[i] -p[i]-t)/2, yr = (x[i] + y[i]+ p[i]-t)/2;
		if (t) diso.pb(xl), diso.pb(xr+1);
		else  dise.pb(xl), dise.pb(xr+1);
		t = !t;
		if (p[i])
		{
			p[i]--;
			xl = (x[i] - y[i] -p[i] - t)/2, xr = (x[i] - y[i] + p[i]-t)/2, yl = (x[i] + y[i] -p[i]-t)/2, yr = (x[i] + y[i]+ p[i]-t)/2;
			if (t) diso.pb(xl), diso.pb(xr+1);
			else dise.pb(xl),  dise.pb(xr+1);
			p[i]++;
		}
		
	}
	discretize(dise); discretize(diso);
	for (ll i=0; i<n; ++i) 
	{
		bool t = (x[i]%2 + y[i]%2+ p[i]%2)%2;
		ll xl = (x[i] - y[i] -p[i] - t)/2, xr = (x[i] - y[i] + p[i]-t)/2, yl = (x[i] + y[i] -p[i]-t)/2, yr = (x[i] + y[i]+ p[i]-t)/2;
		if (t) xl = lb(all(diso), xl)-diso.begin(), xr = lb(all(diso), xr+1)-diso.begin(), addo[xl].pb(mp(yl, yr)), delo[xr].pb(mp(yl, yr));
		else  xl = lb(all(dise), xl)-dise.begin(), xr = lb(all(dise), xr+1)-dise.begin(), adde[xl].pb(mp(yl, yr)), dele[xr].pb(mp(yl, yr));
		
		t = !t;
		if (p[i])
		{
			p[i]--;
			xl = (x[i] - y[i] -p[i] - t)/2, xr = (x[i] - y[i] + p[i]-t)/2, yl = (x[i] + y[i] -p[i]-t)/2, yr = (x[i] + y[i]+ p[i]-t)/2;
			if (t) xl = lb(all(diso), xl)-diso.begin(), xr = lb(all(diso), xr+1)-diso.begin(), addo[xl].pb(mp(yl, yr)), delo[xr].pb(mp(yl, yr));
			else  xl = lb(all(dise), xl)-dise.begin(), xr = lb(all(dise), xr+1)-dise.begin(), adde[xl].pb(mp(yl, yr)), dele[xr].pb(mp(yl, yr));
			p[i]++;
		}
		
	}
		
	root = new node(-2e9, 2e9);
	for (ll i=0; i<diso.size()-1; ++i)
	{
		for (pi u: addo[i]) root->update(u.f, u.s, 1);
		for (pi u: delo[i]) root->update(u.f, u.s, -1);
		//show2(diso[i], diso[i+1]);
		//show(root->val);
		ans += root->val*(diso[i+1]-diso[i]);
	}
	root = new node(-2e9, 2e9);
	for (ll i=0; i<dise.size()-1; ++i)
	{
		for (pi u: adde[i]) root->update(u.f, u.s, 1);
		for (pi u: dele[i]) root->update(u.f, u.s, -1);
		//show2(dise[i], dise[i+1]);
		//show(root->val);
		ans += root->val*(dise[i+1]-dise[i]);
	}
	print(ans, '\n');

	return 0;
}