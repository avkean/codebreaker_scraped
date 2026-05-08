#include <bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n; string s; cin >> n >> s;
	vector<int> f(n + 1);
	int m = 0;
	int mx = 0;
	for (int i = 0; i < n; ) {
		int j = i;
		while (j < n && s[j] == s[i]) j++;
		int len = j - i;
		f[len]++;
		if (len > mx) mx = len;
		m++;
		i = j;
	}

	vector<int> p(mx + 1);
	for (int i = 1; i <= mx; i++) p[i] = p[i - 1] + f[i];

	vector<int> d(mx + 1);
	for (int l = 1; l <= mx; l++) {
		int t = 0;
		for (int i = 1, q = 1, prev = 0; i <= mx; i += l, q++) {
			int r = i + l - 1;
			if (r > mx) r = mx;
			int cur = p[r];
			t += q * (cur - prev);
			prev = cur;
		}
		d[l] = t - m;
	}

	int l = min(n, mx + 1);
	for (int i = 1; i <= n; i++) {
		while (l > 1 && d[l - 1] <= 2 * i) l--;
		cout << l << ' ';
	}
}
