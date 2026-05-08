#include <bits/stdc++.h>
using namespace std;

int main() {
	int t; cin >> t;
	while (t--) {
		long double x; cin >> x;
		if (abs(x) > 0.25) cout << 0 << '\n';
		else if (x == 0) cout << 1 << '\n';
		else {
			long double tmp = pow(1-4*x, 0.5);
			long double tmp2 = 1-tmp;
			tmp2 = tmp2/(long double)(2*x);
			cout << setprecision(100) << tmp2 << '\n';
		}
	}
}