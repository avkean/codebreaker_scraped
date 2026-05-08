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


int main()
{
	ll t, p, q, lab = 1;
	input(q);
	vector<ll> dp(500005), par(500005, -1), ans(500005);
	vector<vector<ll> > child(500005);
	while (q--)
	{
		input2(t, p);
		if (t==1)
		{
			++lab;
			ans[lab] = 0;
			par[lab] = p;
			dp[lab] = 0;
			ll now = p, dpp = dp[p], ansp = ans[p];
			child[now].pb(1);
			while (now!=-1)
			{
	
				sort(all(child[now]), greater<ll> ());
				while (child[now].size() > 3) child[now].pop_back();
				vector<ll> cop = child[now];
				cop[0]--;
				sort(all(cop), greater<ll>());
				dp[now] = max(dp[now], cop[0]), ans[now] = max(ans[now], cop[0] + ((cop.size() > 1)?cop[1]:0));
				if (par[now]==-1 || (dpp >= dp[now] && ansp >= ans[now])) break;
				ll pos = lb(all(child[par[now]]), dpp+1, greater<ll> ())-child[par[now]].begin();
				if(pos < child[par[now]].size())child[par[now]][pos] = dp[now] + 1;
				dpp = dp[par[now]], ansp  = ans[par[now]];
				ans[par[now]] = max(ans[now], ans[par[now]]);
				now = par[now];
			}
			
		}
		else {print(ans[p], '\n');}
	}
	return 0;
}

