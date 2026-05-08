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

ll h,w, a,b, ans =LLONG_MAX;
vector<vector<ll> > grid;
vector<vector<ll> > dp;
int main()
{
	input4(h,w,a,b);
	grid.assign(h, vector<ll> (w, 0));
	dp.assign(h, vector<ll> (w, 0));
	for (ll i=0; i<h; ++i) for (ll j=0; j<w; ++j) input(grid[i][j]);
	for (ll j=0; j<w; ++j)
	{
		deque<ll> dq;
		for (ll i=0; i<h; ++i)
		{
			while (dq.size() && dq.front() <= i-a) dq.pop_front();
			while  (dq.size() && grid[dq.back()][j] <= grid[i][j]) dq.pop_back();
			dq.pb(i);
			dp[i][j] = grid[dq.front()][j];
			//show2(i, j);
			//show(dp[i][j]);
		}
	}
	for (ll i=a-1; i<h; ++i) 
	{
		deque<ll> dq;
		for (ll j=0; j<w; ++j)
		{
			//show2(i, j);
			while (dq.size() && dq.front() <= j-b) dq.pop_front();
			while (dq.size() && dp[i][dq.back()] <= dp[i][j]) dq.pop_back();
			dq.pb(j);
			//for (ll i=0; i<dq.size(); ++i) show(dq[i]);
			if (j>= b-1) {ans = min(ans, dp[i][dq.front()]);}
		}
	}
	print(ans, '\n');
	return 0;
}
