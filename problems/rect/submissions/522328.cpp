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

vector<pi> dp[3000][3000];


ll MAXN = 5005;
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
	if (i==0) return ;  
	while (i<MAXN)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}



long long count_rectangles(std::vector<std::vector<int> > a)
{
	ll n = a.size(), m = a[0].size() ,ans = 0;
	if( n<= 2 || m <= 2) return 0;
	// horizontal
	for (ll i=0; i<n; ++i) 
	{
		vector<ll> stk;
		for (ll j=0; j<m; ++j)
		{
			while (stk.size() && a[i][stk.back()] < a[i][j])
			{
				if (j - stk.back() -1 > 0)dp[i][stk.back()+1].pb(mp(j-1, 1LL));
				while (stk.size() >= 2 && a[i][stk[stk.size()-2]] == a[i][stk.back()])  stk.pop_back();
				stk.pop_back();
			}
			if(stk.size() && j - stk.back() -1 >0) dp[i][stk.back()+1].pb(mp(j-1, 1LL));
			stk.pb(j);
		}
		stk.clear();

	}
	// vertical
	for (ll i=0; i<m; ++i) 
	{
		vector<ll> stk;
		for (ll j=0; j<n; ++j)
		{
			while (stk.size() && a[stk.back()][i] < a[j][i])
			{
				if (j - stk.back() -1 > 0) dp[stk.back()+1][i].pb(mp(j-1, -1LL));
				while (stk.size() >= 2 && a[stk[stk.size()-2]][i] == a[stk.back()][i]) stk.pop_back();
				stk.pop_back();
			}
			if(stk.size() && j - stk.back() -1 >0) dp[stk.back()+1][i].pb(mp(j-1, -1LL));
			stk.pb(j);
		}
		stk.clear();
	}
	for (ll i=0; i<n; ++i) for (ll j=0; j<m; ++j) sort(all(dp[i][j]));
	for (ll i=n-2; i>=1; --i)for (ll j=m-2; j>=1; --j)
	{
		for (pi & u: dp[i][j])
		{
			if (u.s  > 0) // horizontal
			{
				auto it  = lb(all(dp[i+1][j]), mp(u.f, 0LL));
				if (it!=dp[i+1][j].end() && it->f == u.f && it->s > 0) u.s += it->s;
			}
			else // vertical
			{
				auto it = lb(all(dp[i][j+1]), mp(u.f, -LLONG_MAX));
				if (it!=dp[i][j+1].end() && it->f == u.f && it->s < 0) u.s += it->s;
			}
		}
	}
	for (ll i=1; i<n-1; ++i)for (ll j=1; j<m-1; ++j)
	{
		vector<pii> upd;
		for (pi u: dp[i][j]) 
		{
			//if (u.s > 0) upd.pb(mp(mp(u.s, -(u.f - j + 1)), 1));
			//else upd.pb(mp(mp(u.f- i + 1, u.s), 0));
		}
		for (pi u: dp[i][j]) 
		{
			if (u.s > 0) upd.pb(mp(mp(i-1 + u.s, -u.f), 1));
			else upd.pb(mp(mp(u.f, -j+1+u.s), 0));
		}
		sort(all(upd));
		ll sum = 0;
		for (pii u: upd)
		{
			if (!u.s) {update(abs(u.f.s), 1); sum++;}
			else {ans += sum- ps(abs(u.f.s)-1);}
		}
		for (pii u: upd) if (!u.s) update(abs(u.f.s), -1);
	}
	
	return ans;

}
