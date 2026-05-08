#include <bits/stdc++.h>
using namespace std;

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	int n; cin >> n;
	vector<int> tiles(n+1);
	for (int i = 1; i <= n; i++) 
		cin >> tiles.at(i);
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		if (i <= n/2 && tiles.at(i) != 0) 
			ans = max(ans, n-i+1+(tiles.at(i)-1));
		else if (tiles.at(i) != 0)
			ans = max(ans, i+(tiles.at(i)-1));
	}
	cout << ans;
}
