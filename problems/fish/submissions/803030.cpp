#include "fish.h"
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
#define iloop(m, h) for (auto i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define pll pair<ll, ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
bool cmp(pll a, pll b) {
	return a.second < b.second;
}
long long max_weights(int N, int M, std::vector<int> X, std::vector<int> Y, std::vector<int> W) {
	ll n = N, m = M;
	vector<pll> adj[n];
	iloop(0, m) {
		adj[X[i]].push_back({W[i], Y[i]});
	}
	vector<ll> dp[n], dp2[n];
	ll ans = 0;
	iloop(0, n) {
		ll t = adj[i].size() + 1;
		jloop(0, t) dp[i].push_back(0);
		jloop(0, t) dp2[i].push_back(0);
		
		if (adj[i].size()) sort(adj[i].begin(), adj[i].end(), cmp);
		if (i == 0) continue;
		// ? 2 1
		ll ct = max(dp[i-1].back(), dp2[i-1].back()), pt = dp[i-1].size() - 2, cs = 0;
		dp[i][t-1] = ct;
		jloop(0, t-1) cs += adj[i][j].first;
		ct += cs;
		jloop(t-2, -1) {
			while (pt >= 0 && adj[i-1][pt].second - 1 >= adj[i][j].second) {
				ct = max(ct, max(dp[i-1][pt], dp2[i-1][pt]) + cs);
				pt--;
			}
			cs -= adj[i][j].first;
			if (pt >= 0 && adj[i-1][pt].second == adj[i][j].second) {
				ct = max(ct, max(dp[i-1][pt], dp2[i-1][pt]) + cs);
			}
			dp[i][j] = ct - cs;
		}
		// 1 2 3
		ct = 0, cs = 0, pt = 0;
		jloop(0, t) {
			while (pt < (ll)dp2[i-1].size() - 1 && (j == t-1 || adj[i-1][pt].second <= adj[i][j].second - 1)) {
				ct = max(ct, dp2[i-1][pt] - cs);
				cs += adj[i-1][pt].first;
				pt++;
			}
			if (pt == (ll)adj[i-1].size()) ct = max(ct, dp2[i-1][pt] - cs);
			dp2[i][j] = cs + ct;
		}
		//jloop(0, t) cout << dp2[i][j] << " ";
		//cout << "g" << endl;
		for (auto it : dp[i]) ans = max(ans, it);
		for (auto it : dp2[i]) ans = max(ans, it);
		if (i == 1) continue;
		// 2 1 3
		ct = 0, cs = 0, pt = 0;
		ll pt2 = 0;
		jloop(0, t) {
			while (pt < (ll)dp2[i-2].size() - 1 && (j == t-1 || adj[i-2][pt].second <= adj[i][j].second)) {
				ct = max({ct, dp[i-2][pt], dp2[i-2][pt]});
				pt++;
			}
			if (pt == (ll)adj[i-2].size()) ct = max({ct, dp[i-2][pt], dp2[i-2][pt]});
			while (pt2 < (ll)adj[i-1].size() && (j == t-1 || adj[i-1][pt2].second <= adj[i][j].second - 1)) {
				cs += adj[i-1][pt2].first;
				pt2++;
			}
			dp2[i][j] = max(dp2[i][j], ct + cs);
		}
		//jloop(0, t) cout << dp2[i][j] << " ";
		//cout << "h" << endl;
		// 3 1 2
		ct = 0, cs = 0, pt = 0;
		vector<ll> funny;
		jloop(0, (ll)adj[i-2].size() + 1) {
			while (pt < (ll)adj[i-1].size() && (j == (ll)adj[i-2].size() || adj[i-2][j].second - 1 >= adj[i-1][pt].second)) {
				cs += adj[i-1][pt].first;
				pt++;
			}
			funny.push_back(pt);
		}
		ct = 0, pt = adj[i-2].size();
		jloop(t-1, -1) {
			while (pt >= 0 && (j != t-1 && (pt == (ll)adj[i-2].size() || adj[i-2][pt].second >= adj[i][j].second))) {
				ct = max(ct, funny[pt] + max(dp[i-2][pt], dp2[i-2][pt]));
				pt--;
			}
			dp2[i][j] = max(dp2[i][j], ct);
		}
		for (auto it : dp[i]) ans = max(ans, it);
		for (auto it : dp2[i]) ans = max(ans, it);
	}
	/*iloop(0, n) {
		for (auto it : dp[i]) cout << it << " ";
		cout << endl;
		for (auto it : dp2[i]) cout << it << " ";
		cout << endl;
	}*/
	return ans;
}
