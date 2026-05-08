#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
	ios::sync_with_stdio(0); cout.tie(0); cin.tie(0);
	int n; cin >> n;
	int maxNum = 0;
	for (int i = 0; i < n; i++) {
		int x; cin >> x;
		if (maxNum < abs(x)) {
			maxNum = abs(x);
		}
	}
	cout << maxNum;
	return 0;
}
		