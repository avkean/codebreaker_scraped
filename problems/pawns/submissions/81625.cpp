#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const int p = 998244353;

int qpow(int x, int y) {
	int ans = 1;
	while (y) {
		if (y & 1) ans = 1ll * ans * x % p;
		x = 1ll * x * x % p;
		y = y >> 1;
	}
	return ans;
}

int fac[N];

void init() {
	fac[0] = 1;
	for (int i = 1; i < N; i++) {
		fac[i] = 1ll * fac[i - 1] * i % p;
	}
}

int C(int n, int m) {
	if (n < m) return 0;
	return 1ll * fac[n] * qpow(1ll * fac[m] * fac[n - m] % p, p - 2) % p;
}

int n, m;

void solve() {
	scanf("%d %d", &n, &m);
	long long ans = C(m, n);
	ans -= C(m - n + 1, n);
	if (n % 2 == 0) {
		ans -= C(m - n - 1, n / 2 - 1);
		ans -= C(m - n + 1, n / 2);
	} else {
		ans -= C(m - n, n / 2);
		ans -= C(m - n, n / 2);
	}
	if (n == 3) {
		ans = m - 2;
	}
	printf("%lld\n", (ans % p + p) % p);
}

int main() {
	init();
	int t;
	scanf("%d", &t);
	while (t--) {
		solve();
	}
	return 0;
}
