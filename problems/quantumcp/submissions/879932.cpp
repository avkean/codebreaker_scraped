#include <bits/stdc++.h>
using namespace std;
#define int long long
#pragma GCC optimize("O3")

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int n, q; cin >> n >> q;
	string s; cin >> s;
	char a[n + 1];
	for (int i = 1; i <= n; i++) a[i] = s[i - 1];
	char g; int x;
	while (q--) {
		cin >> g >> x;
		if (g == 'H') {
			if (a[x] == '0') a[x] = '+';
			else if (a[x] == '+') a[x] = '0';
			else if (a[x] == '-') a[x] = '1';
			else if (a[x] == '1') a[x] = '-';
		} else if (g == 'X') {
			if (a[x] == '0') a[x] = '1';
			else if (a[x] == '1') a[x] = '0';
		} else if (g == 'Z') {
			if (a[x] == '+') a[x] = '-';
			else if (a[x] == '-') a[x] = '+';
		}
	}
	for (int i = 1; i <= n; i++) cout << a[i];
	return 0;
}
