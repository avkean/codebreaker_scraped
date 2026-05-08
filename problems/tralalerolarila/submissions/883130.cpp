#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	
	int q; cin >> q;
	while (q--) {
		string s; cin >> s;
		for (auto it: s) {
			if (it != '!') {
				cout << it;
			}
		}
		cout << "\n";
	}
	return 0;
}