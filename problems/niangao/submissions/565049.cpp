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

ll const INF = 1e15;

struct node {
    ll s, e, m; 
    ll val; 
    node * l, * r; 
    node(ll S, ll E) { 
        s = S, e = E, m = (s + e) / 2;
        val = 0;
        l = r = nullptr;
    }
    void create()
    {
		if (s!= e && l==nullptr) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
	}
    void update(ll X, ll V) { 
        if (s == e) val = V;
        else { 
			create();
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
            val = max(l->val, r->val);
        }
    }
    ll bs(ll v) {
        if (s==e) return s;
        create();
        if (l->val >= v) return l->bs(v);
        return r->bs(v);
    }
}* root;

set<pi> ss;

set<pi> ::iterator search(ll l) {return --ss.ub(mp(l, LLONG_MAX));}

void insert(ll l, ll r)
{
	auto it = search(l);
	root->update(it->f, 0);
	if (it->f < l) 
	{
		ss.insert(mp(it->f, l-1));
		root->update(it->f, l - it->f);
	}
	if (r < it->s) 
	{
		ss.insert(mp(r+1, it->s));
		root->update(r+1, it->s - r);
	}
	ss.erase(it);
}


int main()
{
	ll q;
	cin >> q;
	root = new node(1, INF);
	root->update(1, INF);
	ss.insert(mp(1, INF));
	while (q--)
	{
		ll l, x;
		cin >> l >> x;
		if (ss.begin()->f > l || search(l)->s < l + x - 1)
		{
			ll idx = root->bs(x);
			//show(idx);
			insert(idx, idx + x -1);
			cout << idx << ' ' << idx + x  - 1 << endl;
		}
		else 
		{
			insert(l, l + x-1); 
			cout << l << ' ' << l + x-1 << endl;
		}
	}
	
	
	return 0;
}

