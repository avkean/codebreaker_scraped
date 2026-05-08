// fakefun
#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
#define endl '\n'
#define x first
#define y second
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
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef __int128  sll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

vector<pi> xy;

#define in(l,r, x) (l<=x && r>=x)

bool valid(ll siz, ll left, vector<pi> & xy)
{
	if (xy.empty()) return true;
	ll minx = LLONG_MAX, maxx = LLONG_MIN, miny =LLONG_MAX, maxy = LLONG_MIN;
	for (pi& u: xy)
	{
		minx = min(minx, u.x);
		maxx = max(maxx, u.x);
		miny = min(miny, u.y);
		maxy = max(maxy, u.y);
	}
	if (maxx-minx <= siz*left && maxy-miny <=siz) return true;
	if (maxx-minx <= siz && maxy-miny <=siz*left) return true;
	if (left ==1 ) return false;
	ll newx, newy;
	vector<pi> newxy;
	newx = minx, newy = miny;
	for (pi& u: xy) if (! (in(newx, newx + siz, u.x) && in(newy, newy + siz, u.y) )) newxy.pb(u);
	if (valid(siz, left-1, newxy)) return true;
	newxy.clear();
	newx = minx, newy = maxy - siz;
	for (pi& u: xy) if (! (in(newx, newx + siz, u.x) && in(newy, newy + siz, u.y) )) newxy.pb(u);
	if (valid(siz, left-1, newxy)) return true;
	newxy.clear();
	newx = maxx -siz , newy = miny;
	for (pi &u: xy) if (! (in(newx, newx + siz, u.x) && in(newy, newy + siz, u.y) )) newxy.pb(u);
	if (valid(siz, left-1, newxy)) return true;
	newxy.clear();
	newx = maxx -siz , newy = maxy  - siz;
	for (pi& u: xy) if (! (in(newx, newx + siz, u.x) && in(newy, newy + siz, u.y) )) newxy.pb(u);
	if (valid(siz, left-1, newxy)) return true;
	return false;
	
}
int main()
{
	ll n;
	input(n);
	xy.resize(n);
	for (ll i=0; i<n; ++i) input2(xy[i].x, xy[i].y);
	ll lo = 1, hi = 2e9;
	while (lo!=hi)
	{
		ll mid = (lo+hi)/2;
		if (valid(mid, 3, xy)) hi = mid;
		else lo = mid+1;
	}
	print(lo, '\n');
	return 0;
}
