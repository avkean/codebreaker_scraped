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


ll n, k, ans = 0;
ll MAXN = 100005;
vector<ll> fenwick(MAXN,0);
 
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
	while (i<MAXN)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}


ll query(ll l, ll r)
{
	if (l>r) return 0;
	return ps(r) - ps(l-1);
}

ll a[100005], b[100005], c[100005];

unordered_map<ll, ll> h;


void dnc(ll from, ll to)
{
	if (from >= to) return;
	ll mid = (from + to)/2;
	vector<pi> upd, que;
	for (ll i=from; i<=mid; ++i) upd.pb(mp(c[i], b[i]));
	for (ll i=mid+1; i<=to; ++i) que.pb(mp(c[i], b[i]));
	sort(all(que), greater<pi> ());sort(all(upd), greater<pi> ());
	ll idx = 0;
	for (pi u: que)
	{
		while (idx < upd.size() && upd[idx].f > u.f)  update(upd[idx++].s, 1);
		ans += query(1, n) - query(max(1LL, u.s - k), min(n, u.s+k));
	}
	for (ll i=0; i<idx; ++i) update(upd[i].s, -1);
	dnc(from, mid); dnc(mid+1, to);
	
}


int main()
{
	//freopen("friendcross.in", "r", stdin);
	//freopen("friendcross.out", "w", stdout);
	input2(n, k);
	for (ll i=0; i<n; ++i) {input(a[i]); h[a[i]] = i;}
	for (ll i=0; i<n; ++i) {input(b[i]); c[i] = h[b[i]];}
	dnc(0, n-1);
	print(ans, '\n');
	
	
	return 0;
}

