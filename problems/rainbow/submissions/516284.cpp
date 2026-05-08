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
ll const INF = 1e15;

vector<set<ll> > pt, he, ve, w;
ll maxx = -INF, minx = INF, maxy = -INF, miny = INF;

struct node {
    int s, e, m; 
    vector<ll> yy; 
    node * l, * r; 
    node(int S, int E, vector<set<ll> >  & data) { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) { 
			
            l = new node(s, m, data); 
            r = new node(m + 1, e, data); 
            yy.resize(l->yy.size() + r->yy.size());
            merge(all(l->yy), all(r->yy), yy.begin());
        }
        else {for (ll u: data[s]) yy.pb(u);}
    }

    ll query(int S, int E, ll le, ll ri) {
		if (S > E) return 0;
        if (s == S && e == E) return ub(all(yy), ri) - lb(all(yy), le);
        else if (E <= m) return l -> query(S, E, le, ri);
        else if (S >= m + 1) return r -> query(S, E, le, ri);
        else return l -> query(S, m, le, ri) + r -> query(m + 1, E, le, ri);
    }
}* pt1, *he1, *ve1, *w1;



void set_water(ll x, ll y)
{
	// add 4 corners of sq
	pt[x].insert(y);
	pt[x].insert(y+1);
	pt[x+1].insert(y);
	pt[x+1].insert(y+1);
	// edges connecting x, y to x, y+1 is (x, y)
	he[x].insert(y);
	he[x+1].insert(y);
	// edges connecting x, y to x+1, y is 
	ve[x].insert(y);
	ve[x].insert(y+1);
	
	// just the point itself
	w[x].insert(y);
	// set bounderies
	minx = min(minx, x); maxx = max(maxx, x);
	miny = min(miny, y); maxy = max(maxy, y);
}

void init(int R, int C, int sr, int sc, int M, char *S)
{
	pt.resize(R+10); he.resize(R+10); ve.resize(R+10); w.resize(R+10);
	set_water(sr, sc);
	for (ll i=0; i<M;++i)
	{
		if (S[i]=='N') sr--;
		if (S[i]=='S') sr++;
		if(S[i]=='E') sc++;
		if (S[i]=='W') sc--;
		set_water(sr, sc);
	}
	pt1 = new node(0, R+5, pt);
	he1 = new node(0, R+5, he);
	ve1 = new node(0, R+5, ve);
	w1 = new node(0, R+5, w);
}
int colour(int ar, int ac, int br, int bc)
{
	ll vertices = pt1->query(ar+1, br, ac+1, bc);
	ll edges = he1->query(ar+1, br, ac, bc) + ve1->query(ar, br, ac+1, bc);
	ll extraface = w1->query(ar, br, ac, bc);
	ll component = 1;
	if (minx > ar && maxx < br && miny > ac && maxy < bc) component++;
	return edges - vertices  - extraface + component; 
}

