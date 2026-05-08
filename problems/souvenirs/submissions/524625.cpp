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
#define input(x) scanf("%d", &x);
#define input2(x, y) scanf("%d%d", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%d%c", x, y);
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
typedef int ll;
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll const INF = 2e9;
ll n, q, l, r;
ll arr[100005], ans[300005];
vector<pi> que[100005],  que2[100005];
vector<ll> dis;

struct node {
    int s, e, m; 
    pi minn, maxx;
    node * l, * r; 
    node(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        maxx = mp(-INF,e); minn = mp(INF, e);
        l = r= nullptr;
    }
    
    void create()
    {
		if (l==nullptr && s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
	}
    void update(int X, ll V) { 
        if (s == e) {minn = mp(V, s), maxx = mp(V, s);}
        else { 
			create();
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
            maxx = max(l->maxx, r->maxx);
            minn = min(l->minn, r->minn);
        }
    }
    pi querymax(int S, int E) {
        if (s == S && e == E) return maxx;
        create();
        if (E <= m) return l -> querymax(S, E);
        else if (S >= m + 1) return r -> querymax(S, E);
        else return max(l -> querymax(S, m), r -> querymax(m + 1, E));
    }
    pi querymin(int S, int E) {
        if (s == S && e == E) return minn;
        create();
        if (E <= m) return l -> querymin(S, E);
        else if (S >= m + 1) return r -> querymin(S, E);
        else return min(l -> querymin(S, m), r -> querymin(m + 1, E));
    }
}* root;

struct node2 {
    int s, e, m; 
    ll val; 
    node2 * l, * r; 
    node2(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        val = INF;
        if (s != e) { 
            l = new node2(s, m); 
            r = new node2(m + 1, e); 
        }
    }
    void reset()
    {
		val = INF;
		if (s!=e)
		{
			l->reset();
			r->reset();
		}
	}
    void update(int X, ll V) { 
        if (s == e) val = min(val, V);
        else { 
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
            val = min(l -> val, r -> val);
        }
    }
    ll query(int S, int E) {
        if (s == S && e == E) return val;
        else if (E <= m) return l -> query(S, E);
        else if (S >= m + 1) return r -> query(S, E);
        else return min(l -> query(S, m), r -> query(m + 1, E));
    }
}* root2;


int main()
{
	input(n);
	for (ll i=1; i<=n; ++i) {input(arr[i]); dis.pb(arr[i]);}
	input(q);
	fill(ans, ans +q, INF);
	for (ll i=0; i<q; ++i)
	{
		input2(l, r);
		que[r].pb(mp(l, i));
		que2[l].pb(mp(r, i));
	}
	discretize(dis);
	for (ll i=1; i<=n; ++i) arr[i] = lb(all(dis), arr[i])-dis.begin();
	root = new node(0, dis.size()-1);
	root2 = new node2(1, n);
	for (ll i=1; i<=n; ++i)
	{
		//show(i);
		ll r = dis.size()-1;
		while (arr[i] <= r)
		{
			//show(r);
			pi x = root->querymax(arr[i], r);
			//show2(x.f, x.s);
			if (x.f == -INF) break;
			root2->update(x.f, dis[x.s] - dis[arr[i]]);
			r = (dis[arr[i]] + dis[x.s]-1)/2;
			r = ub(all(dis), r)-dis.begin() - 1;
			//show(r);
		}
		root->update(arr[i], i);
		for (pi u: que[i]) ans[u.s] = min(ans[u.s], root2->query(u.f,i));
	}
	
	for (ll i=0; i<dis.size(); ++i) root->update(i, INF);
	root2->reset();
	for (ll i=n; i>=1; --i)
	{
		//show(i);
		ll r = dis.size()-1;
		while (arr[i] <= r)
		{
			//show(r);
			pi x = root->querymin(arr[i], r);
			//show2(x.f, x.s);
			if (x.f == INF) break;
			root2->update(x.f, dis[x.s] - dis[arr[i]]);
			r = (dis[arr[i]] + dis[x.s]-1)/2;
			r = ub(all(dis), r)-dis.begin() - 1;
			//show(r);
		}
		root->update(arr[i], i);
		for (pi u: que2[i]) ans[u.s] = min(ans[u.s], root2->query(i,u.f));
	}
	for (ll i=0; i<q; ++i) print(ans[i], '\n');
	
	return 0;
}


