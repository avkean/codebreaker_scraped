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
ll const INF = 1e13;
ll n, k, t, x, y, x1, yy, x2, y2;


ll cal2(ll x)
{
	ll d = x/(k+1), m = x%(k+1);
	if (m==0) return d*2;
	return 2 + min(d*2 + m, (d+1)*2 + (k+1 - m));
}


ll cal(ll x1, ll y1, ll x2, ll y2)
{
	ll dx = abs(x1-x2), dy = abs(y1-y2);
	ll d1 = dx/(k+1), d2 = dy/(k+1), m1 = dx%(k+1), m2 = dy%(k+1);
	if (k==1) return dx + dy;
	if (dx==0 && dy==0) return 0;
	if (dx==0) return cal2(dy);
	if (dy==0) return cal2(dx);
	ll ret = cal2(dx) + cal2(dy);
	if (m1 && m2) 
	{
		ret = min(ret, cal2(abs(dx + k+1)) + cal2(dy));
		ret = min(ret, cal2(abs(dx - k-1)) + cal2(dy));
		ret = min(ret, cal2(abs(dy + k+1)) + cal2(dx));
		ret = min(ret, cal2(abs(dy - k-1)) + cal2(dx));
		ret = min(ret, cal2(abs(dx + k+1)) + cal2(abs(dy + k+1)));
		ret = min(ret, cal2(abs(dx - k-1)) + cal2(abs(dy + k+1)));
		ret = min(ret, cal2(abs(dx + k+1)) + cal2(abs(dy - k - 1)));
		ret = min(ret, cal2(abs(dx - k-1)) + cal2(abs(dy - k - 1)));
	}
	else if (m1 || m2)ret = min(ret,  cal2(dx) + cal2(dy)  - 2);
	return ret;
	
}



int main()
{
	input2(n, k);
	deque<vector<ll> > dist(n-1);
	deque<vector<pi> > floors(n-1);
	input4(x1, yy, x2, y2);
	for (ll i=0; i<n-1; ++i)
	{
		input(t);
		while (t--)
		{
			input2(x, y);
			dist[i].pb(INF);
			floors[i].pb(mp(x, y));
			
		}
	}
	dist.push_front(vector<ll> (1, 0));
	dist.pb(vector<ll> (1, INF));
	floors.push_front(vector<pi> (1, mp(x1, yy)));
	floors.pb(vector<pi> (1, mp(x2, y2)));
	for (ll i=0; i<floors.size()-1; ++i)
	{
		for (ll j=0; j<floors[i].size() ; ++j) for (ll k=0; k<floors[i+1].size(); ++k)
		{
			dist[i+1][k] = min(dist[i+1][k], dist[i][j] + cal(floors[i][j].f, floors[i][j].s, floors[i+1][k].f, floors[i+1][k].s));
		}
	}
	print(dist.back()[0], '\n');
	
	return 0;
}

