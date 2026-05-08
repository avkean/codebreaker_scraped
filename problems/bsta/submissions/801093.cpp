#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	int l,r; cin >> l >> r;
	int a=0;
	while (r-l > 1) {
		int m = (l+r)/2;
		a++;
		if (m-l < r-m) l=m;
		else r=m;
	}
	cout << l+1 << ' ' << a << '\n';
}