#include <bits/stdc++.h>
using namespace std;
#define int long long


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int n; cin >> n;
	vector<int> h(n);
	vector<bool> cons(n,false);
	vector<pair<int,int>> a;
	for (int i = 0; i < n; i++) {
		cin >> h[i];
		a.push_back({h[i],i});
	}
	sort(a.begin(),a.end());
	int ci = 0; int ans = 0;
	for (int i = n-1; i > -1; i--) {
		ci++;
		int f = a[i].first; int s = a[i].second;
		cons[s] = true;
		if (s != n-1) {
			if (cons[s + 1]) {
				ci--;
			}
		}
		if (s != 0) {
			if (cons[s - 1]) {
				ci--;
			}
		}
		if (n != 0) {
			if (a[i-1].first == f) {
				continue;
			}
		}
		ans = max(ans,ci);
	}
	cout << ans;
} 
