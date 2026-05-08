#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	int n; cin >> n;
	int k; cin >> k;
	int count = 0;
	int total = 0; for (int i = 0; i < n; i++) {
		int x; cin >> x; total += x*n;
		while (total >= 1e18) {count++;  total -= 1e18;}
	}
	char ans[20];
	for (int i = 0; i < 20; i++) ans[i] = '0';
	if (count >= 10) ans[0] = '0'+count/10;
	ans[1] = count%10+'0';
	for (int i = 2; i < 20; i++) ans[i] = '0'+(total/(int)pow(10,(19-i)))%10;
	for (int i = 0; i < 20; i++) {
		if (ans[i] != '0') {for (int j = i; j < 20; j++) cout << ans[j]; return 0;}
	}
}