#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#pragma GCC optimize("O3")

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int n; cin >> n;
	while (n--) {
		int a, b; cin >> a >> b;
		cout << a * b / gcd(a, b) << '\n';
	}
	return 0;
}
