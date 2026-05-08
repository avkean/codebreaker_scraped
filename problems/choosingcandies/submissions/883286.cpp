#include <bits/stdc++.h>
using namespace std;

int main () {
	int n, k, i, j, a[2006], cnt;
	cin >> n >> k;
	cnt = 0;
	for (i = 0; i < n; i++) {
		cin >> a[i];
	}
	for (i = 0; i < n; i++) {
		for (j = i + 1; j < n; j++) {
			if ((a[i] + a[j]) >= k) cnt++;
		}
	}
	cout << cnt;
	return 0;
}