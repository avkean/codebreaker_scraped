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
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll const INF = 1e18;
ll n, r, c, ansx, ansy;
ll x[1000005], y[1000005], tx[1000005], ty[1000005], h[1000005];


pi intersect(pi a, pi b) {return mp(max(a.f, b.f), min(a.s, b.s));}

bool check(ll x)
{
	pi xx = mp(-INF, INF),  yy = mp(-INF, INF);
	for (ll i=0; i<n; ++i)
	{
		if (x < h[i]) return 0;
		xx = intersect(xx, mp(tx[i] - (x - h[i]), tx[i] + (x - h[i])));
		yy = intersect(yy, mp(ty[i] - (x - h[i]), ty[i] + (x - h[i])));
	}
	if (xx.f > xx.s || yy.f > yy.s) return 0;
	if ((xx.f + yy.f)%2 && xx.f == xx.s && yy.f == yy.s) return 0;
	if ((xx.f + yy.f)%2 && xx.f < xx.s) xx.f++;
	else if ((xx.f + yy.f)%2) yy.f++;
	ansx = (xx.f - yy.f)/2, ansy = (xx.f + yy.f)/2;
	return 1;
	
}


int main()
{
	input3(r, c,  n);
	for (ll i=0; i<n; ++i) {input3(x[i], y[i], h[i]); tx[i] = x[i] + y[i]; ty[i] = y[i] - x[i];}
	ll lo = 0, hi = 1e18;
	while (lo!=hi)
	{
		ll mid = (lo+hi)/2;
		if (check(mid)) hi = mid;
		else lo = mid+1; 
	}
	assert(check(lo));
	printf("%lld %lld %lld\n", ansx, ansy, lo);
	return 0;
}
