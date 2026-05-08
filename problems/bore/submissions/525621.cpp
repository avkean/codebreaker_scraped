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
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll dp[100005][1005];
ll ans[1005];
vector<ll> save[1005];
ll dis[100005];
ll cnt = 0, x, q;
string ss;

int main()
{
	getline(cin, ss);
	for (ll i=0; i<ss.length(); ++i)
	{
		if(ss[i] <= '9' && ss[i] >= '0') dis[++cnt] = i;
		else if (ss[i] >= 'a' && ss[i] <= 'z') dis[++cnt] = i;
		else if (ss[i] >= 'A' && ss[i] <= 'Z') dis[++cnt] = i;
	}
	//show(cnt);
	ll maxlen = 100;
	if (cnt <= 1000) maxlen = 1000;
	for (ll len = 1; len <= maxlen; ++len)
	{
		ans[len] = -1;
		for (ll i=1; i<=cnt-len+1; ++i)
		{
			if (len <=2) dp[i][len] = (tolower(ss[dis[i+len-1]]) == tolower(ss[dis[i]]));
			else dp[i][len] = (tolower(ss[dis[i+len-1]]) == tolower(ss[dis[i]])) && dp[i+1][len-2];
			if (dp[i][len] && ans[len] <  dis[i+len-1] - dis[i] + 1)
			{
				ans[len] = dis[i+len-1] - dis[i] + 1;
				save[len].clear();
				save[len].pb(i);
			}
			else if (dp[i][len] && ans[len] ==  dis[i+len-1] - dis[i] + 1)
			{
				save[len].pb(i);
			}
			//show3(i, len, dp[i][len]);
		}
	}
	cin >> q;
	//show(q);
	while (q--)
	{
		input(x);
		//show(ans[x]);
		for (ll u: save[x]) { cout << ss.substr(dis[u], ans[x]) << endl;}
		cout << endl;
	}
	
	
	
	return 0;
}

