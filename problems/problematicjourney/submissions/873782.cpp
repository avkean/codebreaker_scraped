#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	int n, e, k;
	cin >> n >> e >> k;
	
	vector<pair<int, int>> adj[n];
	for (int i=0; i<e; i++) {
		int a, b, x;
		cin >> a >> b >> x;
		a--;
		b--;
		adj[a].push_back({b, x});
		adj[b].push_back({a, x});
	}
	int best_ans[n];
	memset(best_ans, -1, sizeof best_ans);
	queue<pair<int, pair<int, int>>> pq;
	pq.push({0, {0, 0}});
	
	while (!pq.empty()) {
		auto x = pq.front();
		int curr = x.second.first;
		int curr_qns = x.first;
		int dist = x.second.second;
		pq.pop();
		
		for (auto [child, qns] : adj[curr]) {
			if (dist < k) {
				if (best_ans[child] == -1) {
					best_ans[child] = max(curr_qns, qns);
					pq.push({best_ans[child], {child, dist+1}});
				}
				if (best_ans[child] > max(curr_qns, qns)) {
					best_ans[child] = max(curr_qns, qns);
					pq.push({best_ans[child], {child, dist+1}});
				}
			}
		}
	}
	
	cout << best_ans[n-1];
}
