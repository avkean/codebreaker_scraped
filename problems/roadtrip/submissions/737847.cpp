#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ull = unsigned ll;
using ld = long double;

#define int ll
#define uint ull

using ii = pair<int, int>;
using iii = pair<int, ii>;
#pragma GCC optimize("O3")

constexpr int MAXN = 500'000 + 5;
ii bestOuts[MAXN];

vector<ii> adjlist[MAXN];
void dfsOut(int x, int pa) {
	for (auto [w, ch] : adjlist[x]) {
		if (ch == pa) continue;
		dfsOut(ch, x);
		
		bool success = false;
		
		auto set = [&](int newD) {
			if (newD >= bestOuts[x].first) {
				bestOuts[x].second = bestOuts[x].first;
				bestOuts[x].first = newD;
				success = true;
			}
			else if (newD > bestOuts[x].second) {
				bestOuts[x].second = newD;
				success = true;
			}
		};
		
		set(bestOuts[ch].first + w);
		if (!success) set(bestOuts[ch].second + w);
	}
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    
    int N, T, F; cin >> N >> T >> F;
    for (int i = 0; i < T; ++i) {
		int u, v, w; cin >> u >> v >> w;
		adjlist[u].emplace_back(-w, v);
		adjlist[v].emplace_back(-w, u);
	}
	
	for (int i = 0; i < F; ++i) {
		int u, v, w; cin >> u >> v >> w;
		adjlist[u].emplace_back(w, v);
		adjlist[v].emplace_back(w, u);
	}
	
	dfsOut(0, -1);

	int ans = 0;
	for (int i = 0; i < N; ++i) {
		//cout << bestOuts[i].first << ' ' << bestOuts[i].second << '\n';
		ans = max(ans, bestOuts[i].first + bestOuts[i].second);
	}
	cout << ans;
}

/*
5 1 3
0 2 1
0 1 2
2 3 2
2 4 3

6 2 3
4 5 2
1 2 2
0 1 1
1 4 4
2 3 4

*/
