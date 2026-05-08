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

ll w[100005], inv[100005];
bool vis[100005];
vector<set<ll> > cyc;
int main()
{
	ll n, c, ans = 0;
	input2(n, c);
	for (ll i=1; i<=n; ++i) 
	{
		vis[i] = 0;
		input(w[i]);
		inv[w[i]] = i;
		ans += abs(w[i]-i);
	}
	ans >>= 1;
	for (ll i=1; i<=n; ++i)
	{
		if (vis[i]) continue;
		ll now = i;
		set<ll> ss;
		while (!vis[now])
		{
			vis[now] = 1;
			ss.insert(now);
			now = w[now];
		}
		cyc.pb(ss);
	}
	printf("%lld %lld\n", ll(n - ll(cyc.size())), ans +  ll(n - ll(cyc.size()))*c);
	while (cyc.size())
	{
		while (cyc.size() && cyc.back().size()<=1) {cyc.pop_back();}
		if (cyc.empty()) break;
		set<ll> & ss = cyc.back();
		set<ll> news;
		ll i = *prev(ss.end());
		ll up = i, down = i;
		while (true)
		{
			//show2(up, down);
			if (up <= w[i] && w[i] < w[up]) break;
			if (inv[down] <= w[i] && w[i] < down) break;
			up = w[up];
			down = inv[down];
		}
		if (up <= w[i] && w[i] < w[up])
		{

			ll now = w[i];
			while (now!=w[up])
			{
				//show(now);
				ss.erase(now);
				news.insert(now);
				now = w[now];
				
			}
			printf("%lld %lld\n", i, up);
			swap(inv[w[i]], inv[w[up]]);
			swap(w[i], w[up]);
		}
		else if (inv[down] <= w[i] && w[i] < down)
		{
			down = inv[down];
			ll now = w[down];
			while (now!=w[i])
			{
				//show(now);
				ss.erase(now);
				news.insert(now);
				now = w[now];
			}
			printf("%lld %lld\n", i, down);
			swap(inv[w[i]], inv[w[down]]);
			swap(w[i], w[down]);
		}
		cyc.pb(news);
	}
	
	
	return 0;
}

