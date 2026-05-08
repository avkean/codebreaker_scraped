#include <bits/stdc++.h>
using namespace std;

#define int long long
signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);

	int n; cin >> n;
	int a = 0;
	for (int i = 0; i < n; i++) {
		int x, y; cin >> x >> y;
		a ^= (1000000008*y)+x;
	}
	if (a==0) cout << 'A' << '\n';
	else cout << 'U' << '\n';
}