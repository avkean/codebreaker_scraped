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
ll n, k, q, ans = LLONG_MAX;
ll a[2005];
vector<pi> pos;
set<ll> ss;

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
	while (i<=n+2)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}

int main()
{
	input3(n,k,q);
	for (ll i=1; i<=n; ++i) {input(a[i]); pos.pb(mp(a[i], i));}
	sort(all(pos));
	for (ll i=0; i<n; ++i)
	{
		fenwick.assign(n+5, 0);
		ss.clear();
		ss.insert(0); ss.insert(n+1);
		for (ll j=0; j<i; ++j) ss.insert(pos[j].s);
		ll counter = 0, ind = i;
		while (counter<q && ind < n)
		{
			ll l = *prev(ss.lb(pos[ind].s)), r = *ss.lb(pos[ind].s);
			if (r-l-1 - (ps(r-1) - ps(l))  >= k) {counter++; update(pos[ind].s, 1); }//
			else {ss.insert(pos[ind].s);}
			ind++;
		}
		//show2(i, ind-1);
		//show(pos[ind-1].f-pos[i].f);
		if (counter == q) ans = min(ans, pos[ind-1].f-pos[i].f);
		//show(ans);
	}
	print(ans, '\n');
	return 0;
}

