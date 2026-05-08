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
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	// coded on phone
	ll n;
	cin >> n;
	ll a[2*n];
	iloop(0, 2*n) cin >> a[i];
	if (n == 1) {
	    cout << a[0] << "\n" << a[1];
	    return 0;
	}
	sort(a, a+2*n);
	ll cs = 0;
	iloop(2, 2*n) cs += a[i];
	bool dp[2*n-1][n][n*100+1], pick[2*n-1][n][n*100+1];
	iloop(0, 2*n-1) jloop(0, n) kloop(0, n*100+1) {
	    if (!i) {
	        dp[i][j][k] = (j+k == 0);
	        continue;
	    }
	    if (!j) {
	        dp[i][j][k] = (k == 0);
	        pick[i][j][k] = 0;
	        continue;
	    }
	    if (k < a[i+1]) {
	        dp[i][j][k] = 0;
	        continue;
	    }
	    if (dp[i-1][j][k]) {
	        dp[i][j][k] = 1;
	        pick[i][j][k] = 0;
	        continue;
	    }
	    if (dp[i-1][j-1][k-a[i+1]]) {
	        dp[i][j][k] = 1;
	        pick[i][j][k] = 1;
	        continue;
	    }
	    dp[i][j][k] = 0;
	}
	ll cpos = INF, ccn = n-1;
	iloop(0, n*100+1) {
	    if (dp[2*n-2][n-1][i] && abs(cs - 2*i) < abs(cs - 2*cpos)) cpos = i;
	}
	//cout << cpos << " ";
	stack<ll> pk;
	queue<ll> upk;
	iloop(2*n-2, 0) {
	    if (pick[i][ccn][cpos]) {
	        pk.push(i);
	        cpos -= a[i+1];
	        ccn--;
	    }
	    else upk.push(i);
	}
	cout << a[0] << " ";
	while (pk.size()) {
	    cout << a[pk.top()+1] << " ";
	    pk.pop();
	}
	cout << "\n";
	while (upk.size()) {
	    cout << a[upk.front()+1] << " ";
	    upk.pop();
	}
	cout << a[1];
}
