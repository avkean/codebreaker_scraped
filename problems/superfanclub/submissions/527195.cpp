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

const ll MAXN = 300005; 
 
ll n, dep, lab=  -1;
vector<pi> arr;
vector<pi> mst[MAXN];

pi query(ll idx, ll x)
{
	//show2(idx, x);
	pi result =  mp(LLONG_MAX, LLONG_MAX); 
	vector<pi> & a = mst[idx];
	ll ind = lb(a.begin(), a.end(), mp(x, -1LL)) - a.begin();
    if (ind < a.size()) result = min(result, mp(abs(x-a[ind].f), a[ind].s));
    if (ind -1 >= 0) 
    {
		ll ind2 = lb(a.begin(), a.end(), mp(a[ind-1].f, -1LL)) - a.begin();
		result = min(result, mp(abs(x-a[ind2].f), a[ind2].s));
	}
	return result;
}

void init(int N, int S[])
{
	dep = N;
	n = (1LL << N) -1;
	arr.resize(n+5);
	arr[1] = mp(0LL, 1LL);
	for (ll i=2; i<=n; ++i) arr[i] = mp(arr[i/2].f + S[i], i);
	for (ll i=2; i<=n; ++i)
	{
		ll now = i;
		while (now!=0)
		{
			mst[now].pb(arr[i]);
			now/=2;
		}
	}
	for (ll i=1; i<=n; ++i) sort(all(mst[i]));
	//for (ll i=0; i<n; ++i) show(in[i]);
	//for (ll i=0; i<n; ++i) show(arr[i].f);
	//show2(arr[in[6]].f, arr[in[8]].f);
}

int find_closest(int F, long long D)
{
	//show(1);
	ll f = F;
	pi ans = mp(D, ll(F));
	//show2(F, D);
	//show2(ans.f, ans.s);
	ans = min(ans, query(F,  D + arr[F].f));
	//show(1);
	//show2(ans.f, ans.s);
	while (F!=1)
	{
		//show(F);
		ll side = F&1;
		F/=2;
		//show2(F, side);
		ans = min(ans, mp(abs(D - (arr[f].f - arr[F].f)), ll(F)));
		//show(arr[in[f]].f);
		//show(arr[in[F]].f);
		if (side) ans = min(ans, query(2*F,  D + 2*arr[F].f- arr[f].f));
		else ans = min(ans, query(2*F + 1, D + 2*arr[F].f - arr[f].f));
		//show2(ans.f, ans.s);
	}
	//show2(ans.f, ans.s);
	return ans.s;
}
