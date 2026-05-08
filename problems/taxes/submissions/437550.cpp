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
typedef pair<ll, pi> pii;

struct line
{
	ll first, second;
	line(ll a, ll b)
	{
		first = a, second = b;
	}
};

ll const blk = 350;
ll offset[150000] = {0};
deque<line> sqrtch[150000];
vector<pair<line, ll> > all [150000];


ll fx(line eq , ll x)
{
	return eq.first*x + eq.second;
}
 

ll query(deque<line>& ch, ll x)
{
	if (ch.empty()) return 0;
	while (ch.size()>1 && fx(ch[0], x)<fx(ch[1],x))
	{
		ch.pop_front();
	}
	return fx(ch[0], x);
}
 
long double intersect(line a, line b)
{
	return (long double) (b.second-a.second)/(a.first-b.first);
}
 
void insert(deque<line>& ch, line eq)
{
	// This deal with edges case with same gradient inserted
	while (!ch.empty()&&ch.back().first==eq.first)
	{
		if (ch.back().second<eq.second){ch.pop_back();}
		else return;
	}
	while (ch.size()>1 && intersect(ch[ch.size()-1], eq) <=intersect(ch[ch.size()-2], eq))
	{
		ch.pop_back();
	}
	ch.push_back(eq);
}

void updatesqrt(ll ind, ll b)
{
	sqrtch[ind].clear();
	ll i=-1;
	while (i+1<all[ind].size() && all[ind][i+1].f.f<b)
	{
		i++;
		all[ind][i].f.s+=all[ind][i].f.f;
	}
	i++;
	if (i>=all[ind].size() || all[ind][i].f.f>b) 
	{
		ll counter= 0;
		for (ll j=all[ind].size()-1; j>=i; --j) counter += all[ind][j].s;
		all[ind].insert(all[ind].begin()+i, mp(line(b,  b*(counter+1)), 1));
	}
	else
	{
		all[ind][i].f.s+=all[ind][i].f.f;
		all[ind][i].s++;
	}
	for (ll i=0; i< all[ind].size(); ++i)  insert(sqrtch[ind],all[ind][i].f );

}

int main()
{
	ll n;
	input(n);
	vector<ll> dis;
	vector<pi> ppl(n+1, mp(0, 0));
	for (ll i=0; i<n; ++i)
	{
		input2(ppl[i].f,ppl[i].s);
		dis.pb(ppl[i].s);
	}
	discretize(dis);
	sort(ppl.begin(), ppl.end()-1);
	ll ans = ppl[0].f*n;
	for (ll i=0; i<n; ++i)
	{
		ll b = lb(dis.begin(), dis.end(), ppl[i].s)-dis.begin();
		ll num = b/blk;
		//show3(b, num, ppl[i].s)
		for (ll i=0; i<num; ++i) offset[i]++;
		updatesqrt(num, ppl[i].s);
		ll now = 0;
		for (ll i=0; i<=(dis.size()-1)/blk; ++i) now = max(now, query(sqrtch[i], offset[i]));
		ans = max(ans, now + ppl[i+1].f*(n-1-i));
		//show(ans);
	}
	print(ans, '\n');
	
	
	return 0;
}
