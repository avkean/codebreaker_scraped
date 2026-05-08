#include <bits//stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<long long, null_type, less<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_set;
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;
#define ll long long
#define ld long double
#define iloop(m, h) for (ll i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define lloop(m, h) for (auto l = m; l != h; l += (m < h ? 1 : -1))
#define iloop_(m, h, g) for (auto i = m; i != h; i += g)
#define jloop_(m, h, g) for (auto j = m; j != h; j += g)
#define kloop_(m, h, g) for (auto k = m; k != h; k += g)
#define lloop_(m, h, g) for (auto l = m; l != h; l += g)
#define getchar_unlocked _getchar_nolock // comment before submission
#define pll pair<ll, ll>
#define plll pair<ll, pll>
#define pllll pair<pll, pll>
#define vll vector<ll>
#define qll queue<ll>
#define dll deque<ll>
#define pqll priority_queue<ll>
#define gll greater<ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
ll p2[5005], pf[5005], n, memo[5005][5005];
string s;
ll dp(ll l, ll r) {
	if (r-l <= 0) return 0;
	if (memo[l][r] != -1) return memo[l][r];
	if (s[l] == ')') return memo[l][r] = dp(l+1, r);
	if (s[r] == '(') return memo[l][r] = dp(l, r-1);
	if (s[l] == '?' && s[r] == '?') return memo[l][r] = (p2[pf[r-1] - pf[l]] + dp(l, r-1) + dp(l+1, r))%MOD2;
	if (s[l] == '?') return memo[l][r] = (p2[pf[r-1] - pf[l]] + dp(l+1, r-1) + dp(l+1, r))%MOD2;
	if (s[r] == '?') return memo[l][r] = (p2[pf[r-1] - pf[l]] + dp(l+1, r-1) + dp(l, r-1))%MOD2;
	return memo[l][r] = (p2[pf[r-1] - pf[l]] + dp(l+1, r-1))%MOD2;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	memset(memo, -1, sizeof(memo));
	p2[0] = 1;
	iloop(1, 5005) p2[i] = (2*p2[i-1])%MOD2;
	cin >> s;
	n = s.length();
	iloop(0, n) pf[i] = (i ? pf[i-1] : 0) + (s[i] == '?');
	cout << dp(0, n-1);
}

