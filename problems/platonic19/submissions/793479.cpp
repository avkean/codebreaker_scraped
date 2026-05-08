#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> H;
vector<vector<pair<int, int>>> adjlist;
vector<set<pair<int, int>>> ss;

int dfs(int n, int p, int cpl) {
	int ans = 0;
	ss[n].insert({ cpl - H[n], 1 });
	for (auto i : adjlist[n]) {
		if (i.first == p) continue;
		ans += dfs(i.first, n, cpl + i.second);
		if (ss[n].size() < ss[i.first].size()) swap(ss[n], ss[i.first]);
	}
	for (auto i : adjlist[n]) {
		if (i.first == p) continue;
		for (auto j : ss[i.first]) {
			auto iter = ss[n].lower_bound({ cpl * 2 - j.first, 0 });
			if (iter != ss[n].end() && iter->first == cpl * 2 - j.first) ans += iter->second * j.second;
		}
		for (auto j : ss[i.first]) { 
			auto iter = ss[n].lower_bound({ j.first, 0 });
			if (iter != ss[n].end() && iter->first == j.first) {
				j.second += iter->second;
				ss[n].erase(iter);
			}
			ss[n].insert(j);
		}
		ss[i.first].clear();
	}
	return ans;
}

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int N, a, b, c; cin >> N;
	adjlist.resize(N, {});
	ss.resize(N, {});
	for (int i = 0; i < N; i++) {
		cin >> a;
		H.push_back(a);
	}
	for (int i = 0; i < N - 1; i++) {
		cin >> a >> b >> c; a--, b--;
		adjlist[a].push_back({ b, c });
		adjlist[b].push_back({ a, c });
	}
	cout << dfs(0, -1, 0) << '\n';
}