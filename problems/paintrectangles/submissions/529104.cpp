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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;


ll n, x1[500005], x2[500005], yy1[500005], yy2[500005];
vector<ll> disx, disy;
vector<ll> add[500005], del[500005];
ll const INF = 1e16;
ll ok[500005];

ll get_max(set<ll> & ss)
{
	if (ss.size()) return *(--ss.end());
	else return -1LL;
}


struct node{

    int s, e, m; 
    set<ll> yes, no;
    ll minn, maxx;
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2;
       minn = -1, maxx = -1;
       if (s!=e)
       {
		   l = new node(s, m);
		   r = new node(m+1, e);
	   }
 
    }
    void merge()
    {
		if (s==e)
		{
			minn = get_max(no);
			maxx = get_max(yes);
			if (maxx < minn) maxx = -1; // failed
		}
		else
		{
			minn = max(min(l->minn, r->minn), get_max(no));
			maxx = max(l->maxx, r->maxx);
			maxx = max(maxx, get_max(yes));
			if (maxx < minn) maxx = -1; // failed
		}
		
		
	}
	void update(int S, int E, ll V, ll where)
	{ 
       if(s==S && e==E) 
       {
		   if (where == 0) yes.insert(V);
		   else if (where==1) yes.erase(V);
		   else if (where==2) no.insert(V);
		   else no.erase(V);
	   }
       else{ 
           if(E <= m) l->update(S, E, V, where); 
           else if (m < S) r->update(S, E, V, where); 
           else l->update(S, m, V, where),r->update(m+1, E, V, where);
       }
       merge();
    }


} *root;
 


int main()
{
	input(n);
	for (ll i=0; i<n; ++i)
	{
		input4(x1[i], yy1[i], x2[i], yy2[i]);
		disx.pb(x1[i]); disx.pb(x2[i]); 
		disy.pb(yy1[i]); disy.pb(yy2[i]); 
	}
	discretize(disx); discretize(disy); 
	ll x = disx.size(), y = disy.size();
	for (ll i=0; i<n; ++i)
	{
		x1[i] = lb(all(disx), x1[i])-disx.begin();
		x2[i] = lb(all(disx), x2[i])-disx.begin();
		yy1[i] = lb(all(disy), yy1[i])-disy.begin();
		yy2[i] = lb(all(disy), yy2[i])-disy.begin();
		add[x1[i]].pb(i);
		del[x2[i]].pb(i);
		
	}
	fill(ok, ok + n, 0);
	root = new node(0,y-1);
	for (ll i=0; i<x; ++i)
	{
		//show(i);
		for (ll u: add[i]) {root->update(yy1[u], yy2[u]-1, u, 0);}
		for (ll u: del[i]) { root->update(yy1[u], yy2[u]-1, u, (ok[u]?3:1));}
		while (root->maxx > - 1)
		{
			ll now = root->maxx;
			//show(now);
			ok[now] = 1;
			root->update(yy1[now], yy2[now]-1, now, 1);
			root->update(yy1[now], yy2[now]-1, now, 2);
		}
	}
	ll ans = 0;
	for (ll i=0; i<n; ++i) ans += ok[i];
	print(ans + 1, '\n');
	
	
	return 0;
}

