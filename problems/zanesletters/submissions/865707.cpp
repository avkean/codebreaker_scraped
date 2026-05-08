#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int n,q; cin >> n >> q;
	map<vector<int>,int> mp;
	for (int i=0;i<n;i++) {
		vector<int> arr(q);
		for (int j=0;j<q;j++) {
			cin >> arr[j];
		}
		sort(arr.begin(), arr.end());
		mp[arr]++;
	}
	int maxx=-1;
	for (auto it=mp.begin(); it!=mp.end(); ++it) {
		int a = it->second;
		maxx=max(maxx,a);
	}
	cout << maxx;
}
