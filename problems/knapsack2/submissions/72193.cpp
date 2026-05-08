#include <bits/stdc++.h>
using namespace std;
const int N = 5005, M = 727727;
int n, sum, a[N], f[N], p[N];

bitset <M> b[N];

int main() {
	cin >> n >> sum;
	int X = 0;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		X += a[i];
	}
	if (X < sum) {
		cout << -1 << endl;
		return 0;
	}
	
	int cur = 1; // break item
	while (cur <= n && sum >= 0) {
		sum -= a[cur]; // -
		cur++;
	}
	
	const int bias = M / 2;
	
	for (int i = 1; i <= n; i++) {
		p[i] = i;
	}
	mt19937 mt(0);
	shuffle(p + 1, p + n + 1, mt);
	
	b[0].set(bias + sum);
	for (int j = 1; j <= n; j++) {
		int i = p[j];
		if (i < cur) {
			b[j] = b[j - 1] | (b[j - 1] << a[i]); // +
		} else {
			b[j] = b[j - 1] | (b[j - 1] >> a[i]); // -
		}
	}
	if (!b[n][bias]) {
		cout << -1 << endl;
		return 0;
	}
	
	int val = bias;
	for (int j = n; j >= 1; j--) {
		int i = p[j];
		if (i < cur) {
			if (b[j - 1][val]) {
				f[i] = 1;
			} else {
				f[i] = 0; val -= a[i];
			}
		} else {
			if (b[j - 1][val]) {
				f[i] = 0;
			} else {
				f[i] = 1; val += a[i];
			}
		}
	}
	
	int tot = 0;
	for (int i = 1; i <= n; i++) {
		tot += f[i];
	}
	cout << tot << endl;
	for (int i = 1; i <= n; i++) {
		if (f[i]) cout << i << ' ';
	}
	
	return 0;
}
