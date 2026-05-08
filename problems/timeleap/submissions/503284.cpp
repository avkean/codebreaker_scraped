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

ll n, q, t, a, b, c,d;
pi v[300005];

struct road
{
	// (lot, hit) - range of optimal time to start (to minimise pw)
	// time - time taken to finish
	// pw  - power lost
	ll lot, hit, time, pw;
	road(ll a = 0, ll b = 0, ll c = 0, ll d = 0) {lot = a, hit = b, time = c, pw = d;}
	road operator +(const road& other)
	{
		road ret;
		ret.time = time + other.time;
		ret.pw = pw + other.pw;
		ll endtl = lot + time, endtr = hit + time;
		if (max(endtl, other.lot) <= min(endtr, other.hit)) // overlap
		{
			ret.lot = max(endtl, other.lot) - time;
			ret.hit = min(endtr, other.hit) - time;
		}
		else if (endtr < other.lot) // just wait
		{
			ret.lot = ret.hit = hit;
			ret.time += other.lot - endtr;
		}
		else // use power to reverse time
		{
			ret.lot = ret.hit = lot;
			ret.time -= endtl - other.hit;
			ret.pw += endtl - other.hit;
		}
		return ret;
		
	}
};

struct node {
    ll s, e, m; 
    road val; 
    node * l, * r; 
    node(ll S, ll E) { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
            val = l->val + r->val;
        }
        else {val = road(v[s].f, v[s].s, 1, 0);}
    }
    void update(ll X) { 
        if (s == e) val = road(v[s].f, v[s].s, 1, 0);
        else { 
            if (X <= m) l -> update(X); 
            else r -> update(X); 
            val = l -> val + r -> val; 
        }
    }
    road query(ll S, ll E) {
        if (s == S && e == E) return val;
        else if (E <= m) return l -> query(S, E);
        else if (S >= m + 1) return r -> query(S, E);
        else return l -> query(S, m) + r -> query(m + 1, E);
    }
}* root1, *root2;



int main()
{
	input2(n,q);
	for (ll i=n-1; i>=1; --i) {input2(v[i].f, v[i].s); v[i].s--;}
	if (n>1) root2 = new node(1, n-1);
	reverse(v+1, v+n);
	if (n>1) root1 = new node(1, n-1);
	while (q--)
	{
		input(t);
		if (t==1)
		{
			input3(a, b, c);
			v[a].f = b, v[a].s = c-1;
			if (n>1) root1->update(a);
			v[n-a].f = b, v[n-a].s = c-1;
			if (n>1) root2->update(n-a);
			
		}
		else
		{
			input4(a,b , c, d);
			if (a==c) {print(max(0LL, b-d), '\n'); continue;}
			road x;
			if (a<c){ x = root1->query(a, c-1);}
			else {a = n-a;  c = n- c;  x = root2->query(a+1, c);}
			//show3(x.lot, x.hit, x.time); show(x.pw);
			if (b < x.lot) x.pw += max(0LL, x.lot + x.time - d);
			else if (b > x.hit) x.pw += (b - x.hit) + max(0LL, x.hit + x.time - d);
			else x.pw += max(0LL, b + x.time - d);
			print(x.pw, '\n');
		}
	}
	return 0;
}

