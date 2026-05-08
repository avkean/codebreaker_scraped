#include <bits/stdc++.h>
using namespace std;
#define int long long

int am[27][27];

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	string l; int l2; int n; cin >> l2 >> n; cin >> l;
	char a,b; int c;
	for (int i = 1; i < 27; i++) {
		for (int j = 1; j < 27; j++) {
			if (i == j) {
				am[i][j] = 0;
			} else {
				am[i][j] = LLONG_MAX/2 - 1;
			}
		}
	}
	for (int i = 0; i < n; i++) {
		cin >> a >> b >> c;
		if (a != b) {
			am[a-'a'+1][b-'a'+1] = min(am[a-'a'+1][b-'a'+1],c);
		}
	}
	for (int k = 1; k < 27; k++) {
		for (int i = 1; i < 27; i++) {
			for (int j = 1; j < 27; j++) {
				am[i][j] = min(am[i][j],am[i][k] + am[k][j]);
			}
		}
	}
	int ans = 0;
	for (int i = 0; i < l2/2; i++) {
		int j = l2-i-1;
		int ci = l[i]-'a'+1; int cj = l[j]-'a'+1;
		int closest = LLONG_MAX;
		for (int k = 1; k < 27; k++) {
			if (am[ci][k] == LLONG_MAX/2 - 1) {
				continue;
			} else if (am[cj][k] == LLONG_MAX) {
				continue;
			}
			closest = min(closest,am[ci][k] + am[cj][k]);
		}
		if (closest == LLONG_MAX/2 - 1) {
			cout << -1;
			exit(EXIT_SUCCESS);
		}
		ans += closest;
	}
	cout << ans;
}