#include <bits/stdc++.h>
using namespace std;
#define int long long

int l, r, ans;
vector<pair<int, int>> walls, intervals;

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> l >> r;
	for (int i = 0; i < r; i++) {
		int x; cin >> x;
		int used = 0;
		walls.clear();
		for (int j = 0; j < x; j++) {
			int tmp; cin >> tmp;
			walls.push_back({used, used+tmp-1});
			used += tmp;
		}
		used = l-used;
		for (auto [l, r] : walls) 
			if (l+used <= r) intervals.push_back({l+used, r});
	}
	
	if (!intervals.empty()) {	
		ans = 0;
		sort(intervals.begin(), intervals.end());
		int l = intervals[0].first, r = intervals[0].second;
		
		for (int i = 1; i < (int)intervals.size(); i++) {
			auto [left, right] = intervals[i];
			if (left > r+1) {
				ans += r - l + 1;
				l = left; r = right;
			} else {
				r = max(r, right);
			}
		}
		ans += r - l + 1;
	} else ans = 0;
	
	cout << ans << '\n';
}