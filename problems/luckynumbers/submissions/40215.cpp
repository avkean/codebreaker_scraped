#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

int K; LL v[6], w[6] = {1, 10, 100, 1000, 10000, 100000};
int Q; LL f[1000005];

int main() {
	scanf("%d", &K);
	for (int i = 0; i < 6; i++)
		scanf("%lld", &v[i]);
	memset(f, 0xcf, sizeof f);
	f[0] = 0;
	for (int i = 0; i < 6; i++) {
		int k = 3 * (K - 1);
		for (int j = 0; j < 30; j++) {
			LL x = min(k, 1 << j);
			k -= x;
			if (!x) continue ;
			LL V = v[i] * x, W = 3 * w[i] * x;
			for (int k = 1000000; k >= W; k--)
				f[k] = max(f[k], f[k - W] + V);
		}
	}
	for (int i = 0; i < 6; i++) {
		for (int k = 1000000; k >= 0; k--) {
			for (int j = 0; j < 10; j++) {
				LL V = v[i] * (j % 3 ? 0 : j / 3), W = j * w[i];
				if (k >= W) f[k] = max(f[k], f[k - W] + V);
			}
		}
	}
	scanf("%d", &Q);
	while (Q--) {
		int x;
		scanf("%d", &x);
		printf("%lld\n", f[x]);
	}
	return 0;
}
// i hate long long