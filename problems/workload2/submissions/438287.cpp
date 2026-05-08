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
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> piii;
typedef pair<pi, pi> pii;
// general
ll n, q, t, a, b, c;
ll cntq = 0, ct = 0;
pi lesson[40005]; // lesson container
vector<pii> queries;
ll ans[40005];
piii from[40005], to[40005]; // update storage
// 3D Mo's algorithm
ll blk = 1200;
bool mo3d(pii a, pii b)
{
	if (a.f.f/blk != b.f.f/blk) return a.f.f/blk < b.f.f/blk;
	if (a.f.s/blk != b.f.s/blk)return a.f.s/blk < b.f.s/blk;
	return a.s.f < b.s.f;
}
// Static range update
ll srq[40005] =  {0};
void insert(ll l, ll r) {srq[l]++, srq[r+1]--;}
void remove(ll l, ll r) {srq[l]--, srq[r+1]++;}

int main()
{
	
	input2(n, q);
	for (ll i=1; i<=n; ++i) input2(lesson[i].f, lesson[i].s);
	for (ll i=0; i<q; ++i)
	{
		input(t);
		if (t==1)
		{
			input2(a, b)
			queries.pb(mp(mp(a, b), mp(ct, cntq)));
			cntq++;
		}
		else
		{
			input3(a,b, c);
			ct++;
			from[ct] = mp(a, lesson[a]);
			lesson[a] = mp(b,c);
			to[ct] = mp(a, lesson[a]);
		}
	}
	sort(queries.begin(), queries.end(), mo3d);
	ll l = 1, r= 0, timing = ct;
	for (ll i=0; i<cntq; ++i)
	{
		ll left = queries[i].f.f, right =  queries[i].f.s, t = queries[i].s.f, ind = queries[i].s.s;
		while (r<right) 
		{
			r++;
			insert(lesson[r].f,  lesson[r].s);
		}
		while (r>right) 
		{
			remove(lesson[r].f,  lesson[r].s);
			r--;
		}
		while (l<left)
		{
			remove(lesson[l].f,  lesson[l].s);
			l++;
		}
		while (l>left)
		{
			l--;
			insert(lesson[l].f,  lesson[l].s);
		}
		while (timing<t)
		{
			timing++;
			if (from[timing].f>=left && from[timing].f<=right) 
			{
				remove(from[timing].s.f, from[timing].s.s);
				insert(to[timing].s.f, to[timing].s.s);
			}
			lesson[from[timing].f] =to[timing].s;
		}
		while (timing>t)
		{
			if (from[timing].f>=left && from[timing].f<=right) 
			{
				remove(to[timing].s.f, to[timing].s.s);
				insert(from[timing].s.f, from[timing].s.s);
			}
			lesson[from[timing].f] =from[timing].s;
			timing--;
		}
		ll ret = 0, now = 0;
		for (ll j=1; j<=40000; ++j)
		{
			now+=srq[j];
			ret = max(ret, now);
		}
		ans[ind] = ret;
	}
	for (ll i=0; i<cntq; ++i) print(ans[i], '\n');
	
	return 0;
}

