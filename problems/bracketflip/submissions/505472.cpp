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


int main()
{
	ll n, ans = 0;
	input(n);
	string s;
	cin >> s;
	vector<ll> dp(2*n + 5, 0);
	vector<ll> dp2(n+ 5, 0);
	priority_queue<ll, vector<ll> ,greater<ll> > pq;
	pq.push(0);
	dp[n] = 1;
	ll ps = 0, ban = 0;
	for (ll i=0; i<n; ++i)
	{
		if (s[i]=='(') ps++; 
		else ps--; 
		dp2[i] = ps;
	}
	if (abs(ps)%2) {print(0LL, '\n'); return 0;}
	ps/=2;
	for (ll i=0; i<n; ++i) if (dp2[i]< 2*ps) ban++;
	ll now = 0;
	bool flag = 1;
	for (ll i=0; i<n; ++i)
	{
		if (dp2[i] < 2*ps) ban--;
		if (s[i]=='(') now++;
		else now--;
		if (now < 0) flag = 0;
		while (pq.size() && pq.top()*2 < now) {dp[pq.top() + n]--; pq.pop();}
		if (ban ==0) ans += dp[now-ps + n];
		if (flag) {dp[now + n]++; pq.push(now);}
	}
	print(ans, '\n');
	return 0;
}
