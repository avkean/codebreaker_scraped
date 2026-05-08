#include <cstdio>
#include <queue>
using namespace std;

int main() {
	vector<int> f(1250);
	f[0] = 1;
	for (int i = 1; i < 1250; ++i) {
		if (i % 5) {
			f[i] = f[i - 1] * i % 625;
		} else {
			f[i] = f[i - 1];
		}
	}
	vector<int> p313(500);
	p313[0] = 9376;
	for (int i = 1; i < 500; ++i) {
		p313[i] = p313[i - 1] * 313 % 10000;
	}
	int t;
	scanf("%d", &t);
	while (t--) {
		long long n;
		scanf("%lld", &n);
		if (n < 8) {
			int ans[8] = {1, 1, 2, 6, 24, 12, 72, 504};
			printf("%d\n", ans[n]);
			continue;
		}
		long long k = 0;
		for (long long i = n; i /= 5;) {
			k += i;
		}
		int ans = p313[k % 500];
		for (long long i = n; i; i /= 5) {
			ans = ans * f[i % 1250] % 10000;
		}
		printf("%04d\n", ans);
	}
}
