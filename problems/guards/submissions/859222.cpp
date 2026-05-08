#pragma GCC optimize("O3,inline")
#include <bits/stdc++.h>
 
using namespace std;
 
using ll = long long;
#define int ll
 
using ii = pair<int, int>;
using iii = pair<int, ii>;
 
constexpr int MAXN = 8000 + 5;
constexpr int INF = 1e18 + 5;
constexpr int LOG = 20;

int prefSum[MAXN];

int cost(int l, int r) {
	return (r-l+1) * (prefSum[r] - prefSum[l-1]);
}

void dnc_compute(int l, int r, int opt_l, int opt_r, vector<int> &dp_prev, vector<int> &dp_curr) {
	if (l>r) return;
	int m = (l+r)>>1; int best = INF; int opt = -1;
	int st = opt_l; int en = min(m-1, opt_r);
	for (int k = st; k <= en; k++) {
		int v = dp_prev[k] + cost(k + 1, m);
		if (v < best) {
			best = v; opt = k;
		}
	}

	assert(opt >= 1);
	
	dp_curr[m] = best;
	if (l == r) return;
	dnc_compute(l, m-1, opt_l, opt, dp_prev, dp_curr);
	dnc_compute(m+1, r, opt, opt_r, dp_prev, dp_curr);
}

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

	int N, G; cin >> N >> G;
	for (int i = 1; i <= N; ++i) {
		int x; cin >> x;
		prefSum[i] = prefSum[i-1] + x;
	}
	
	int ans = INF;
	vector<int> dp_prev(N+1);
	for (int i = 1; i <= N; ++i) {
		dp_prev[i] = prefSum[i] * i;
	}
	
	ans = min(ans, dp_prev[N]);
	
	vector<int> dp_curr(N+1);
	for (int i = 2; i <= G; ++i) {
		dnc_compute(i, N, i - 1, N - 1, dp_prev, dp_curr);
		ans = min(ans, dp_curr[N]);
		swap(dp_prev, dp_curr);
	}
	
	cout << ans;
}
