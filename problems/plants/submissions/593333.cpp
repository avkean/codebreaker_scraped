#include <bits/stdc++.h>
//#include "includeall.h"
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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

struct node {

    int s, e, m; 
    pi val; 
    ll lazy; 
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2;
       lazy = 0; 
       if (s!=e)
       {
		   l = new node(s, m); 
		   r = new node(m + 1, e);
		   val = min(l->val, r->val);
	   }
	   else {val = mp(0, s);}
 
    }
	void propogate()
	{
       if (lazy==0) return; 
       val.f+=lazy; 
       if (s != e){ 
           l->lazy+=lazy;
           r->lazy+=lazy;
       }
       lazy=0; 
    }
	void update(int S, int E, ll V)
	{ 
	   propogate();
       if(s==S && e==E) lazy += V; 
       else{ 
           if(E <= m) l->update(S, E, V); 
           else if (m < S) r->update(S, E, V); 
           else l->update(S, m, V),r->update(m+1, E, V);
           l->propogate(),r->propogate();
           val = min(l->val, r->val); 
       }
    }
    pi query(int S, int E)
	{
       propogate(); 
       if(s == S && e == E) return val; 
       if(E <= m) return l->query(S, E); 
       else if(S >= m+1) return r->query(S, E); 
       else return min(l->query(S, m), r->query(m+1, E)); 
    }


} *root, *root2;
 
ll n, K, h[200005], lo[200005][25], hi[200005][25], distl[200005][25], distr[200005][25];

void upd1(ll l, ll r, ll k)
{
	if (l <= r) root->update(l, r, k);
	else {root->update(l, n-1, k); root->update(0, r, k);}
}

void upd2(ll l, ll r, ll k)
{
	if (l <= r) root2->update(l, r, k);
	else {root2->update(l, n-1, k); root2->update(0, r, k);}
}

void init(int k, std::vector<int> r)
{
	n = r.size(); K = k;
	root = new node(0, n-1);
	root2 = new node(0, n-1);
	for (ll i=0; i<n; ++i) {root->update(i, i, r[i]); root2->update(i, i, r[i]);}
	//for (ll i=0; i<n; ++i) show(root2->query(i, i).f);
	vector<ll> order;
	for (ll i=0; i<n; ++i)
	{
		while (root2->query(0, n-1).f == 0)
		{
			ll pos = root2->query(0, n-1).s;
			upd1((pos + 1)%n, (pos + k - 1)%n, 1);
			root2->update(pos, pos, 1e18);
			//for (ll i=0; i<n; ++i) show(root2->query(i, i).f);
			
		}
		ll now = root->query(0, n-1).s; order.pb(now);
		// delete effect of r
		upd1((now - k + 1 + n)%n, (now-1 + n)%n, -1);
		upd2((now - k + 1 + n)%n, (now-1 + n)%n, -1);
		// delete effect of while ... 
		upd1((now + 1)%n, (now + k - 1)%n, -1);
		root->update(now, now, 1e18);
	}
	reverse(all(order));
	// find direct parent
	for (ll i=0; i<n; ++i) h[order[i]] = i;
	set<ll> ss;
	for (ll i=0; i<k-1; ++i) ss.insert(h[i]);
	for (ll i=k-1, cnt = 0; cnt < n; cnt++, i = (i + 1)%n)
	{
		auto it = ss.ub(h[i]);
		if (it==ss.begin()) lo[i][0] = -1;
		else lo[i][0] = order[*prev(it)], distl[i][0] = (i - lo[i][0] + n)%n;
		ss.erase(h[(i-k+1 + n)%n]); ss.insert(h[i]);
	}
	ss.clear();
	for (ll i=k-1; i>0; --i) ss.insert(h[i]);
	for (ll i=0, cnt = 0; cnt < n; cnt++,  i = (i - 1 + n)%n)
	{
		auto it = ss.ub(h[i]);
		if (it==ss.begin()) hi[i][0] = -1;
		else hi[i][0] = order[*prev(it)], distr[i][0] = (hi[i][0] - i + n)%n;
		ss.erase(h[(i + k -1 + n)%n]); ss.insert(h[i]);
	}
	// twok decomp
	for (ll i=1; i<=20; ++i) for (ll j=0; j<n; ++j) 
	{
		if (lo[j][i-1]==-1) distl[j][i] = -1, lo[j][i] = -1;
		else distl[j][i] = distl[j][i-1] + distl[lo[j][i-1]][i-1], lo[j][i] = lo[lo[j][i-1]][i-1];
		if (hi[j][i-1]==-1) distr[j][i] = -1,hi[j][i] = -1;
		else distr[j][i] = distr[j][i-1] + distr[hi[j][i-1]][i-1], hi[j][i] = hi[hi[j][i-1]][i-1];
		
	}
	
}
int compare_plants(int x, int y)
{
	ll ans;
	if (h[x] > h[y]) {ans = 1;}
	else {ans = -1, swap(x, y);}
	ll low = x, dl = 0;
	for (ll i=20; i>=0; --i)
	{
		if (lo[low][i]==-1) continue;
		if (h[lo[low][i]] > h[y]) 
		{
			dl += distl[low][i];
			low = lo[low][i];
		}
	}
	ll high = x, dr = 0;
	for (ll i=20; i>=0; --i)
	{
		if (hi[high][i]==-1) continue;
		if (h[hi[high][i]] > h[y]) 
		{
			dr += distr[high][i];
			high = hi[high][i];
		}
	}
	if (dl+K-1 < (x -y +n )%n && dr + K-1< (y-x+n)%n) return 0; // ambiguous
	return ans;
	
}
