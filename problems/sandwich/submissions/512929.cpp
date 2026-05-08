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
//#define input(x) scanf("%lld", &x);
//#define input2(x, y) scanf("%lld%lld", &x, &y);
//#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
//#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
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

ll n, q, l, r;
ll a[2500005];
vector<pi> que[2500005], que2[2500005];
ll ans[2500005], group[2500005], hi[2500005];
unordered_map<ll, ll> last;
vector<ll> ingrp[2500005];


ll MAXN = 2500005;
vector<ll> fenwick;
 
ll ps(ll i)
{
	if (i==0) return 0;
	ll sum=0;
	while (i>0)
	{
		sum+=fenwick[i];
		i-=i&(-i);
	}
	return sum;
}
void update(ll i, ll v)
{
	while (i<n+2)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}

ll rangequery(ll l, ll r)
{
	return ps(r) - ps(l-1);
}


void read(char &c) {
    static char buf[1000000];
    static char *p = buf, *q = buf;
    c = p == q && (q = (p = buf) +
    fread(buf, 1, 1000000, stdin),
    p == q) ? EOF : *p++;
}

void input(ll &x) {
    char c; read(c);
    while (c != '-' && !isdigit(c))
        read(c);
    bool y = 0;
    if (c == '-') {
        y = 1; read(c);
    }
    x = 0;
    while (isdigit(c)) {
        x = x * 10 + c - '0';
        read(c);
    }
    if (y) x = -x;
}


int main()
{
	input(n); input(q);
	for (ll i=1; i<=n; ++i) input(a[i]);
	for (ll i=0; i<q; ++i)
	{
		input(l); input(r);
		ans[i] = 0;
		que[r].pb(mp(l, i));
		que2[l].pb(mp(r, i));
	}
	deque<ll> dq;
	// count pair (x, y) where x!=y
	//Subtask 3
	//for (ll i=0; i<q;++i) print(ans[i], '\n');
	// count pair (x, y) where x==y
	// all x group will end in range except the largest element
	// seperate into group of x not interesected by bigger element
	ll grp = 0;
	dq.clear();
	for (ll i=1; i<=n; ++i)
	{
		while (dq.size() && a[dq.back()] <= a[i]) dq.pop_back();
		// if can join last group
		ll nxt = ((dq.size())?dq.back():0);
		if  (last[a[i]] > nxt) group[i] = group[last[a[i]]];
		else group[i] = grp++;
		last[a[i]] = i;
		ingrp[group[i]].pb(i);
		dq.pb(i);
		for (pi u: que[i]) {hi[u.s] = *lb(all(dq), u.f); }
	}
	dq.clear();
	// calculate for overlapping from front + edges case of largest element group
	fenwick.assign(n+5, 0);
	for (ll i=1; i<=n; ++i) 
	{
		while (dq.size() && a[dq.back()] <= a[i] )dq.pop_back();
		if (dq.size() && a[dq.back()] > a[i]) {update(dq.back(), 1);}
		dq.pb(i);
		
		if (ingrp[group[i]].back() == i) 
		{
			vector<ll> & now = ingrp[group[i]];
			for (ll j=0; j<now.size(); ++j) {update(now[j], ll(now.size()) - j);}
		}
		for (pi u: que[i])
		{
			ans[u.s] += rangequery(u.f, i);
			//show2(u.s, rangequery(u.f, i));
			vector<ll> & now  = ingrp[group[hi[u.s]]];
			ll l = lb(all(now), u.f)-now.begin();
			ll r = ub(all(now), i)-now.begin();
			// if these edges case indeed did not intersect within (u.s, i)
			if (l > 0 && r < now.size()) ans[u.s] += (r-l)*(r+1-l)/2;
		}
		
	}
	//for (ll i=0; i<q;++i) print(ans[i], '\n');
	// calculate for overlapping from back + offset double counting - repeat
	fenwick.assign(n+5, 0);
	dq.clear();
	for (ll i=n; i>0;--i)
	{
		//show(i);
		while (dq.size() && a[dq.back()] <= a[i] ) dq.pop_back();
		if (dq.size() && a[dq.back()] > a[i]) {update(dq.back(), 1);}
		dq.pb(i);
		if (ingrp[group[i]][0] == i) 
		{
			vector<ll> & now = ingrp[group[i]];
			for (ll j=0; j<ll(now.size())-1; ++j) {update(now[j], j+1); update(now.back(), -1-j);}
			
		}
		for (pi u: que2[i]) ans[u.s] += rangequery(i, u.f);
	}
	
	for (ll i=0; i<q;++i) print(ans[i], '\n');
	return 0;
}


