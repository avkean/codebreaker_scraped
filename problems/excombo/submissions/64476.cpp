/**
 *    author: zhougz
 *    created: 03/12/2021 20:39:50
**/
#include <bits/stdc++.h>

using namespace std;

struct dat {
	long long d;
	int c;
	int s;
	int h;
	bool operator<(const dat &rhs) const {
		return h > rhs.h;
	}
};

long long slv(const int k, const vector<dat> &v) {
	const int n = v.size();
	int pre[n + 1]; // pre[i] means look at prefix sum from [0, pre[i]]
	for (int i = 1; i <= n; i++) {
		const dat tmp = {0, 0, 0, v[i - 1].s};
		pre[i] = upper_bound(v.begin(), v.end(), tmp) - v.begin();
	}
	vector<vector<long long>> dp(k + 1, vector<long long>(n + 1));
	for (int i = 0; i <= k; i++) {
		for (int j = 1; j <= n; j++) {
			dp[i][j] = dp[i][j - 1];
			if (i - v[j - 1].c >= 0) {
				dp[i][j] = max(dp[i][j], dp[i - v[j - 1].c][pre[j]] + v[j - 1].d);
			}
		}
	}
	return dp[k][n];
}

// Do note that the first index is k and not n for a reason.
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n, k;
	cin >> n >> k;
	vector<dat> norm, spec, moves;
	norm.reserve(n);
	spec.reserve(50);
	moves.reserve(50 + 52 * 52);
	for (int i = 0, d, c, s, h; i < n; i++) {
		cin >> d >> c >> s >> h;
		if (c == 0) {
			if (h >= s) {
				cout << -1;
				return 0;
			}
			norm.push_back({d, c, s, h});
		} else {
			spec.push_back({d, c, s, h});
			moves.push_back({d, c, s, h});
		}
	}
	sort(norm.begin(), norm.end());
	assert(spec.size() <= 50);
	// the dummies
	spec.push_back({-1, -1, 1'000'000, 1'000'000}); // begin
	spec.push_back({-1, -1, -1, -1}); // end
	int pre[norm.size() + 1];
	for (int i = 1; i <= (int)norm.size(); i++) {
		pre[i] = upper_bound(norm.begin(), norm.end(), dat{0, 0, 0, norm[i - 1].s}) - norm.begin();
	}
	dat dp[norm.size() + 1];
	for (int i = 0; i < (int)spec.size(); i++) {
		fill(dp, dp + norm.size() + 1, dat{0, 0, 0, 0});
		for (int j = 1; j <= (int)norm.size(); j++) {
			dp[j] = dp[j - 1];
			if (dp[pre[j]].d == 0) {
				if (spec[i].h >= norm[j - 1].s && norm[j - 1].d > dp[j].d) {
					dp[j] = norm[j - 1];
				}
			} else if (dp[pre[j]].d + norm[j - 1].d > dp[j].d) {
				dp[j].d = dp[pre[j]].d + norm[j - 1].d;
				dp[j].h = norm[j - 1].h;
				dp[j].s = dp[pre[j]].s;
			}
		}
		for (const auto &sp : spec) {
			int pre_s = upper_bound(norm.begin(), norm.end(), dat{0, 0, 0, sp.s}) - norm.begin();
			if (dp[pre_s].d != 0) {
				moves.push_back(dp[pre_s]);
			}
		}
	}
	sort(moves.begin(), moves.end());
	cout << slv(k, moves);
	return 0;
}
