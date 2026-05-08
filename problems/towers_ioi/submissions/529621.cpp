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

unordered_map<ll, ll> hh;
ll n, h[100005], v[100005], leftt[100005], rightt[100005];

// Segment Tree to store height

struct node {
    ll s, e, m; 
    ll minn, maxx, maxdif, mindif;
    node * l, * r; 
    node(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
            maxx = max(l->maxx, r->maxx);
            minn = min(l->minn, r->minn);
            maxdif = max(max(l->maxdif, r->maxdif), r->maxx - l->minn);
            mindif = min(min(l->mindif, r->mindif), r->minn - l->maxx);
        }
        else {maxx = minn = h[s];  maxdif = 0;}
    }
	ll querymin(int S, int E) {
		if(S > E) return 1e12;
        if (s == S && e == E) return minn;
        else if (E <= m) return l -> querymin(S, E);
        else if (S >= m + 1) return r -> querymin(S, E);
        else return min(l -> querymin(S, m), r -> querymin(m + 1, E));
    }
    ll querymax(int S, int E) {
		if(S > E) return -1e12;
        if (s == S && e == E) return maxx;
        else if (E <= m) return l -> querymax(S, E);
        else if (S >= m + 1) return r -> querymax(S, E);
        else return max(l -> querymax(S, m), r -> querymax(m + 1, E));
    }
    pii querymaxdif(int S, int E) {
        if (s == S && e == E) return mp(mp(minn, maxx), maxdif);
        else if (E <= m) return l -> querymaxdif(S, E);
        else if (S >= m + 1) return r -> querymaxdif(S, E);
        else 
        {
			pii ret, x = l -> querymaxdif(S, m), y = r -> querymaxdif(m + 1, E);
			ret.s = max(max(x.s, y.s), y.f.s - x.f.f);
			ret.f.f = min(x.f.f, y.f.f);
			ret.f.s = max(x.f.s, y.f.s);
			return ret;
		}
    }
    pii querymindif(int S, int E) {
        if (s == S && e == E) return mp(mp(minn, maxx), mindif);
        else if (E <= m) return l -> querymindif(S, E);
        else if (S >= m + 1) return r -> querymindif(S, E);
        else 
        {
			pii ret, x = l -> querymindif(S, m), y = r -> querymindif(m + 1, E);
			ret.s = min(min(x.s, y.s), y.f.f - x.f.s);
			ret.f.f = min(x.f.f, y.f.f);
			ret.f.s = max(x.f.s, y.f.s);
			return ret;
		}
    }
    ll bisect_left(ll left, ll right, ll v)
	{
		if (s==e) return ((maxx>=v)? s: LLONG_MIN);
		if (e==right)
		{
			if (maxx<v) return LLONG_MIN;
			if (left>m || r->maxx >= v) return r->bisect_left(left,right,v);
			else return l-> bisect_left(left, m, v);
		}
		else if (right <=m ) return l->bisect_left(left,right,v);
		else
		{
			ll res = r-> bisect_left(left, right, v);
			if (res==LLONG_MIN && left <= m) return l->bisect_left(left,m,v);
			else return res;
		}
	}
	ll bisect_right(ll left, ll right, ll v)
	{
		if (s==e) return ((maxx>=v)? s: LLONG_MAX);
		if (s==left)
		{
			if (maxx<v) return LLONG_MAX;
			if (right<=m || l->maxx >= v) return l-> bisect_right(left,right,v);
			else return r-> bisect_right(m+1, right, v);
		}
		else if (left>m) return r->bisect_right(left,right,v);
		else
		{
			ll res = l-> bisect_right(left, right, v);
			if (res==LLONG_MAX && right>m) return r->bisect_right(m+1,right,v);
			else return res;
		}
	}

}* root1;

// Merge Sort tree to store max D

struct node2 {
    int s, e, m; 
    vector<pi> sorted;
    vector<ll> smin, smax;
    node2 * l, * r; 
    node2(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        if (s != e) { 
            l = new node2(s, m); 
            r = new node2(m + 1, e); 
            sorted.resize(e-s+1); smin.resize(e-s+1); smax.resize(e-s+1);
            merge(all(l->sorted), all(r->sorted), sorted.begin());
            smin[e-s] = smax[e-s] = sorted[e-s].s;
            for (ll i=e-s-1; i>=0; --i) 
            {
				smin[i] = min(smin[i+1], sorted[i].s);
				smax[i] = max(smax[i+1], sorted[i].s);
			}
        }
        else 
        {
			sorted.pb(mp(v[s], s));
			smin.pb(s); smax.pb(s);
		}
    }
    pii query(ll S, ll E, ll d)
    {
        if (s == S && e == E) 
        {
			ll idx = lb(all(sorted), mp(d, -1LL))-sorted.begin();
			pii res = mp(mp(((idx > e-s)?LLONG_MAX: smin[idx]), ((idx > e-s)?LLONG_MIN: smax[idx])), sorted.size() - idx);
			return res;
		}
        else if (E <= m) return l -> query(S, E, d);
        else if (S >= m + 1) return r -> query(S, E, d);
        else 
        {
			pii res1 = l->query(S, m, d), res2 = r->query(m+1, E, d), res;
			res.f.f = min(res1.f.f, res2.f.f);
			res.f.s = max(res1.f.s, res2.f.s);
			res.s = res1.s + res2.s;
			return res;
		}
    }
}* root2;


void init(int N, std::vector<int> H)
{
	n = N;
	for (ll i=0; i<n; ++i) {h[i] = H[i]; hh[H[i]] = i;}
	root1 = new node(0, n-1);
	deque<ll> dq;
	for (ll i=0; i<n; ++i)
	{
		while (dq.size() && h[dq.back()] > h[i]) dq.pop_back();
		leftt[i] = dq.size()?dq.back():-1LL;
		dq.pb(i);
	}
	dq.clear();
	for (ll i=n-1; i>=0; --i)
	{
		while (dq.size() && h[dq.back()] > h[i]) dq.pop_back();
		rightt[i] = dq.size()?dq.back():-1LL;
		dq.pb(i);
	}
	for (ll i=0; i<n; ++i)
	{
		ll res = LLONG_MAX;
		//show2(leftt[i],  rightt[i]);
		if (leftt[i] !=-1 ) res = min(res, root1->querymax(leftt[i]+1, i-1) - h[i]);
		if (rightt[i] !=-1 ) res = min(res, root1->querymax(i + 1, rightt[i]-1) - h[i]);
		v[i] = res;
		//show(v[i]);
	}
	root2 = new node2(0, n-1);
}
int max_towers(int L, int R, int D)
{
	ll ans = 0;
	if (R-L <=1) return 1;
	pii res = root2->query(L, R, D);
	ans = res.s;
	if (res.s == 0) {ans++; res.f.f = res.f.s = hh[root1->querymin(L, R)];}
	if (0 <= res.f.f -1)
	{
		ll idx = root1->bisect_left(0, res.f.f-1, h[res.f.f] + D);
		
		//show(idx);
		if (idx >= L && root1->querymaxdif(L, idx).s >= D) ans++;
	}
	if (res.f.s+1 <= n-1)
	{
		ll idx = root1->bisect_right(res.f.s+1, n-1, h[res.f.s] + D);
		//show(idx);
		if (idx <= R && root1->querymindif(idx, R).s <= -D) ans++;
	}
	return max(1LL, ans);
}
