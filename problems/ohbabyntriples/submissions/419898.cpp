#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
struct range
{
	ll l, r, v;
};
bool compare(range a, range b)
{
	return a.l<b.l;
}
ll n, m;
vector<range> ranges;
set<pi> monoset;
unordered_map<ll,ll> possible;
set<pi> nxt;
void insert(ll r, ll v)
{
	if (monoset.empty()) {monoset.insert(mp(r, v)); return;}
	auto it = monoset.lb(mp(r, -1LL));
	if (it!=monoset.end() && it->s<=v) return;
	if (it!=monoset.end() && it->f==r) {it = monoset.erase(it); }
	while (it!=monoset.end())
	{
		if (it->s>=v) it = monoset.erase(it);
		else break;
	}
	monoset.insert(mp(r, v));
}

bool solve(ll x)
{
	nxt.clear();
	possible.clear();
	monoset.clear();
	possible[0] = 1;
	for (ll i=0; i<n; ++i)
	{
		ll l = ranges[i].l, r = ranges[i].r, v = ranges[i].v;
		while (nxt.size() && nxt.begin()->f<=l)
		{
			ll ind = nxt.begin()->s;
			insert(ranges[ind].r, ranges[ind].v);
			nxt.erase(nxt.begin());
		}
		if (v>x) continue;
		if (possible[l-1])
		{
			possible[r] = 1;
			insert(r,v);
			continue;
		}
		auto it = monoset.lb(mp(l, -1));
		if (!(it!=monoset.end() && it->s+v<=x && it->f<r)) continue;
		ll bound = it->f;
		possible[r] = 1;
		nxt.insert(mp(bound+1, i));
	}
	return possible[m];
	
	
}
int main()
{
	input(n); input(m);
	ranges.resize(n);
	for (ll i=0; i<n; ++i) input3(ranges[i].l, ranges[i].r, ranges[i].v);
	sort(ranges.begin(), ranges.end(), compare);
	ll lo = 1, hi = 2e9+5;
	while (lo!=hi)
	{
		ll mid = (lo+hi)/2;
		if (solve(mid)) hi = mid;
		else lo= mid+1;
	}
	if (lo==2e9+5) {print(-1LL, '\n');}
	else {print(lo, '\n');}
	return 0;
}
