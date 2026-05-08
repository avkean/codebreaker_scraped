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
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll a[100005];

ll gcd(ll a, ll b)
{
    if (a == 0)
        return b;
    return gcd(b % a, a);
}


struct gcd__
{
	vector<pi> stk;
	gcd__(ll v = 1) {stk.clear(); stk.pb(mp(v, 1)); }
	gcd__ operator + (const gcd__ & other)
	{
		vector<pi> ret = stk; 
		const vector<pi> & ot = other.stk;
		for (ll i=0; i<ot.size(); ++i)
		{
			ll now = gcd(ot[i].f, ret.back().f);
			if (ret.back().f == now) ret.back().s += ot[i].s;
			else ret.pb(mp(now, ot[i].s));
		}
		gcd__ ret2; ret2.stk = ret;
		//for (pi u: ret) show2(u.f, u.s);
		return ret2;
	}
	ll cal(const gcd__ & other)
	{
		ll ans = 0, idx = 0, sum = 0;
		const vector<pi> & ot = other.stk;
		//show2(stk.size(), ot.size());
		for (ll i=stk.size()-1; i>=0; --i)
		{
			while (idx < ot.size() && gcd(ot[idx].f, stk[i].f) > 1) sum += ot[idx].s, idx++; 
			ans += sum*stk[i].s;
		}
		//show(ans);
		return ans;
		
	}
};

struct gcd_
{
	gcd__ ps, ss;
	ll cnt;
	gcd_(ll v = 1)
	{
		ps = gcd__(v), ss = gcd__(v);
		cnt = ll(v>1);
	}
	gcd_ merge(gcd_ l, gcd_ r)
	{
		cnt = l.cnt + r.cnt + (l.ss).cal(r.ps);
		ps = l.ps + r.ps;
		ss = r.ss + l.ss;
		return *this;
	}
};



struct node {
    int s, e, m; 
    gcd_ val;
    node * l, * r; 
    node(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) 
        { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
            val.merge(l->val, r->val);
        }
        else {val = gcd_(a[s]);}
    }
    void update(int X) { 
        if (s == e) val = gcd_(a[X]);
        else { 
            if (X <= m) l -> update(X); 
            else r -> update(X); 
            val.merge(l->val, r->val);
        }
    }
    gcd_ query(int S, int E) {
        if (s == S && e == E) return val;
        else if (E <= m) return l -> query(S, E);
        else if (S >= m + 1) return r -> query(S, E);
        else return gcd_().merge(l -> query(S, m), r -> query(m + 1, E));
    }
}* root;



int main()
{
	ll n, q, l, r, t;
	input2(n, q);
	for (ll i=0; i<n; ++i) input(a[i]);
	root = new node(0, n-1);
	while (q--)
	{
		input3(t, l, r);
		if (t==1)
		{
			a[l-1] = r;
			root->update(l-1);
		}
		else
		{
			print(root->query(l-1, r-1).cnt, '\n');
		}
	}
	return 0;
}
//
