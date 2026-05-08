#pragma GCC optimize("O3")

#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <set>
#include <queue>
using namespace std;
#define int long long

vector<vector<pair<int, int>>> adjlist;
vector<pair<int, int>> opt;
vector<priority_queue<int>> pqs;

void dfs(int n) {
	if (adjlist[n].empty()) return;
	for (auto i : adjlist[n]) {
		dfs(i.first);
		if (pqs[n].size() < pqs[i.first].size()) swap(pqs[n], pqs[i.first]);
		while (pqs[i.first].size()) {
			pqs[n].push(pqs[i.first].top());
			pqs[i.first].pop();
		}
		pqs[n].push(opt[i.first].first + i.second);
		pqs[n].push(opt[i.first].second + i.second);
	}
	for (int i = 1; i < adjlist[n].size(); i++) pqs[n].pop();
	opt[n].second = pqs[n].top();
	pqs[n].pop();
	opt[n].first = pqs[n].top();
	pqs[n].pop();
}

int dfs1(int n) {
	int ans = 0;
	for (auto i : adjlist[n]) {
		opt[i.first].second = min(opt[n].second, max(opt[i.first].first, min(opt[i.first].second, opt[n].second - i.second)));
		ans += dfs1(i.first) + abs(opt[n].second - opt[i.first].second - i.second);
	}
	return ans;
}

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int N, M, a, b; cin >> N >> M;
	adjlist.resize(N + M, vector<pair<int, int>>());
	opt.resize(N + M, pair<int, int>(0, 0));
	pqs.resize(N + M, priority_queue<int>());
	for (int i = 1; i < N + M; i++) {
		cin >> a >> b; a--;
		adjlist[a].push_back({i, b});
	}
	dfs(0);
	cout << dfs1(0) << '\n';
}