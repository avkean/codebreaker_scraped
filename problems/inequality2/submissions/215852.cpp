#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

int main() {
	LL n, m;
	cin >> n >> m;
	
	LL x = m / (2 * (n - 1));
	LL r = m - (2 * (n - 1)) * x;
	
	if (r <= x) {
		cout << r << ' ' << x;
		for (int i = 3; i <= n; i++)
			cout << ' ' << 0;
	} else {
		cout << r - (n - 2) << ' ' << x << ' ' << 1;
		for (int i = 4; i <= n; i++)
			cout << ' ' << 0;
	}
	return 0;
}
