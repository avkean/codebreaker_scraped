#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#pragma GCC optimize("O3")

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int n, m; cin >> n >> m;
	int a[n + 1]; for (int i = 1; i <= n; i++) cin >> a[i];
	int sum = 0, curr = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			for (int k = j + 1; k <= n; k++) {
				curr = 1;
				curr = ((((curr % m) * (a[i] % m)) % m) * ((j - i) % m)) % m;
				curr = ((((curr % m) * (a[j] % m)) % m) * ((k - j) % m)) % m;
				curr = ((((curr % m) * (a[k] % m)) % m) * ((k - i) % m)) % m;
				sum += curr; sum %= m;
			}
		}
	}
	cout << sum;
	return 0;
}
