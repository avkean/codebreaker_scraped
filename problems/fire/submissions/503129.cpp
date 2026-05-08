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

ll n, q;
ll const N = 200005;
ll s[200005], l[200005], r[200005], ans[200005];
vector<pii> undo[200005], queries[200005];

struct RURQ{
	
	ll tree1[500005];
	ll tree2[500005];
	
	RURQ(){}
	
	void update(ll l, ll r, ll v){
		ll L = l, R = r;
		for(r++;r <= 2*N;r += (r & -r)){
			tree1[r] -= v;
			tree2[r] -= R*v;
		}
		for(;l <= 2*N;l += (l & -l)){
			tree1[l] += v;
			tree2[l] += (L-1)*v;
		}
	}
	
	ll query(ll r){
		ll R = r;
		ll ans = 0;
		for(;r;r -= (r & -r)){
			ans += R * tree1[r];
			ans -= tree2[r];
		}
		return ans;
	}
	
	ll query(ll l, ll r){
		return query(r) - query(l-1);
	}
}*bt = new RURQ(), *offset = new RURQ();

void updatetime(ll l, ll r, ll v)
{
	bt->update(l+N, N+N, v);
	offset->update(r+1+N, N+N, -v);
	if (r+1-l <=n ) undo[r+1-l].pb(mp(mp(l, r), -v));
}
 

int main()
{
	input2(n, q);
	for (ll i=1; i<=n; ++i) input(s[i]);
	for (ll i=1; i<=q;++i)
	{
		ll t, l, r;
		input3(t, l, r);
		queries[t].pb(mp(mp(l, r), i));
	}
	deque<ll> dq;
	for (ll i=1; i<=n; ++i) 
	{
		while (dq.size() && s[dq.back()] < s[i]) dq.pop_back();
		if(dq.empty()) l[i] = 1 - N;
		else l[i] = dq.back();
		dq.pb(i);
	}
	dq.clear();
	for (ll i=n; i>0; --i) 
	{
		while (dq.size() && s[dq.back()] <= s[i]) dq.pop_back();
		if(dq.empty()) r[i] = N-1;
		else r[i] = dq.back();
		dq.pb(i);
		//show2(l[i], r[i]);
	}
	//show(1);
	for (ll i=1; i<=n; ++i)
	{
		//show(i);
		if (l[i]+1<= r[i]-1) updatetime(l[i]+1, r[i]-1, s[i]);
		//show(i);
		if (l[i]+1<=i-1) updatetime(l[i]+1, i-1, -s[i]);
		//show(i);
		if (i+1<=r[i]-1) updatetime(i+1, r[i]-1, -s[i]);
		//show(i);
	}
	for (ll i=1; i<=n; ++i)
	{
		//show(i);
		for (pii u: undo[i]) 
		{
			//show3(u.f.f, u.f.s, u.s);
			bt->update(u.f.f+N, N+N, u.s);
			offset->update(u.f.s+1+N, N+N, -u.s);
		}
		//show(i);
		for (pii u: queries[i]) ans[u.s] = bt->query(u.f.f-i+N, u.f.s-i+N) + offset->query(u.f.f +N, u.f.s+N);
	}
	for (ll i=1; i<=q; ++i) print(ans[i], '\n');
	return 0;
}

