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
ll const mod = 1e9 + 7;
ll n, k, x, ans;
vector<ll> adj[100005];
ll dp[100005][1LL << 5], hh[5][5], can[40][40];

void dfs(ll x = 1)
{
	for (ll u: adj[x]) dfs(u);
	vector<vector<ll> > prevv(6, vector<ll> (1LL << k, 0)), now(6, vector<ll> (1LL << k, 0));
	for (ll i=1; i<=k; ++i) for (ll j=0; j<(1LL << k); ++j)  prevv[i][j] = ((j)?0:1);
	for (ll u: adj[x])
	{
		now.assign(6, vector<ll> (1LL << k, 0));
		for (ll bit = 0; bit < (1LL << k); ++bit) // prevv
		{
			for (ll bit2 = 1; bit2 < (1LL << k); ++bit2) // from child
			{
				if (bit==0)
				{
					for (ll j=1; j<=k; ++j) now[j][bit2] = (now[j][bit2] + prevv[j][bit]*dp[u][bit2])%mod;
				}
				else
				{
					if (can[bit][bit2] == -1) continue;
					now[can[bit][bit2]][bit|bit2] += prevv[can[bit][bit2]][bit]*dp[u][bit2];
					now[can[bit][bit2]][bit|bit2]%=mod;
				}
			}
		}
		swap(prevv, now);
	}
	for (ll bit = 0; bit < (1LL << k); ++bit) dp[x][bit] = 0;
	for (ll bit = 0; bit < (1LL << k); ++bit) for (ll j=1; j<=k; ++j) {dp[x][bit|(1LL << (j-1))] += prevv[j][bit];dp[x][bit|(1LL << (j-1))]%=mod;}
	//show(x);
	//for (ll i=0; i<(1LL << k); ++i) show(dp[x][i]);
}

void solve()
{
	input2(n, k);
	for (ll i=1; i<=n; ++i) adj[i].clear();
	for (ll i=1; i<=k; ++i) for (ll j=1; j<=k; ++j) input(hh[i][j]);
	for (ll bit = 0; bit < (1LL << k); ++bit)
	{
		for (ll bit2 = 0; bit2 < (1LL << k); ++bit2) 
		{
			bool mark[6];
			fill(mark, mark + 6, 0);
			for (ll i=0; i<k; ++i) for (ll j=0; j<k; ++j) 
			{
				if ((bit2 & (1LL << j)) == 0) continue;
				if ((bit & (1LL << i)) == 0) continue;
				//show2(i, j);
				//show(hh[i+1][j+1]);
				mark[hh[i+1][j+1]] = mark[hh[j+1][i+1]] = 1;
			}
			can[bit][bit2] = -1;
			for (ll i=1; i<=k; ++i) 
			{
				if (!mark[i]) continue;
				//show(i);
				if (can[bit][bit2]!=-1)  {can[bit][bit2] = -1; break;}
				can[bit][bit2] =  i;
			}
			//show3(bit, bit2, can[bit][bit2]);
			//break;
		}
		//break;
	}
	for (ll i=2; i<=n;++i) {input(x); adj[x].pb(i);}
	dfs();
	ans = 0;
	for (ll i=0; i<(1LL << k); ++i) {ans += dp[1][i]; ans%=mod;}
	print(ans, '\n');
	
}

int main()
{
	ll t;;
	input(t);
	while (t--) solve();
	
}

