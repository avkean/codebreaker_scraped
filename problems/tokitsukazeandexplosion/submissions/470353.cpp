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
using namespace std;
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

ld const pie = ld(2.0) * ld(acos(-1.0));

ll n, m;
ld dist[1000005];
pi ppl[1000005];
struct line
{
	ld l, r;
	bool dir;
	line(ld _l = 0, ld _r = 0, bool _dir = 0)
	{
		l = _l, r = _r, dir = _dir;
	}

};
bool compare(line a, line b)
{
	if (a.dir != b.dir) return a.dir < b.dir;
	return a.l < b.l;
} 

line q[1000005];
bool nd[1000005];
ll twok[1000005][25];
bool can(ld maxx)
{
	//some math I cant understand 
	// classic algo
	for (ll i=1; i<=n; ++i)
	{
		ld deg1 = atan2(ppl[i].s,ppl[i].f), deg2 = acos(maxx/dist[i]);
		q[(i-1)*2 + 1] = line(deg1-deg2, deg1+deg2, 0);
		q[(i-1)*2 + 2] = line(deg1-deg2 + pie, deg1+deg2 + pie, 1);
	}
	sort(q+1, q+2*n+1,compare);
	ld minr = 2147483600;
	fill(nd+1, nd+2*n+1, 1);
	for (ll i=2*n; i>0; --i)
	{
		if (q[i].r < minr ) minr = q[i].r;
		else nd[i] = 0;
	}
	ll ind = 0;
	for (ll i=1; i<=n; ++i) if (nd[i]) q[++ind] = q[i];
	for (ll i=1; i<=ind; ++i) q[ind+i] = line(q[i].l + pie, q[i].r + pie, 1);
	// Sliding window + twok decomp
	ll slide = 0;
	for (ll i=1; i<=ind*2; ++i)
	{
		while (slide+1 <= 2*ind && q[i].r >= q[slide+1].l) slide++;
		twok[i][0] = slide + 1;
	}
	for (ll j=1; j<=20; ++j) for (ll i=1; i<=2*ind; ++i)   twok[i][j] = twok[twok[i][j-1]][j-1];
	for(int i=1;i<=ind; ++i)
    {
        ll now = i;
        for (ll j=20; j>=0; --j)
        {
			if (m&(1LL<<j)) now = twok[now][j];
		}
        if(now==0||now>=i+ind) return true;
    }
    return false;
  
}
int main()
{
	input2(n, m);
	ld lo = 0, hi = 1e100;
	for (ll i=1; i<=n; ++i) 
	{
		input2(ppl[i].f, ppl[i].s);
		dist[i] = sqrt(ppl[i].f*ppl[i].f + ppl[i].s*ppl[i].s);
		hi = min(hi, dist[i]);
	}
	if (m>=n) {cout << fixed << setprecision(10) << hi; return 0;}
	while (hi-lo > ld(1e-9))
	{
		ld mid = (lo+hi)/2;
		if (can(mid)) lo = mid;
		else hi = mid;
	}
	cout << fixed << setprecision(10) << lo;
	return 0;
}
