#include <bits/stdc++.h>
using namespace std;
#define int long long
 
void input() {
}
 
void solve() {
	int n; cin >> n;
	int m = n + 1, c = 0;
	for (int i = 0; i < n; i++) {
		int a; cin >> a;
		if (m > a) {
			m = a; c++;
		}
	}
	cout << c << endl;
}
 
signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	if (fopen("test.in", "r")) {
    freopen("test.in", "r", stdin);
    freopen("test.out", "w", stdout);
  }
	input(); solve();
}
