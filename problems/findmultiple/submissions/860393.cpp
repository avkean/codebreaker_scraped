#include <bits/stdc++.h>
using namespace std;
#define int long long
#pragma GCC optimize("O3")

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int a, b, c; cin >> a >> b >> c;
	int target = a / c * c + (a % c > 0) * c;
	if (target > b) cout << -1;
	else cout << target;
	return 0;
}
