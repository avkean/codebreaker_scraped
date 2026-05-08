#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 1500000;
const LL p = 998244353;

LL qpow(LL a, LL b) {
	if (!b) return 1;
	LL t = qpow(a * a % p, b >> 1);
	if (b & 1) t = t * a % p;
	return t;
}

int r[N];

void NTT(int len, LL *a, int op) {
	for (int i = 1; i < len; i++)
		r[i] = (r[i >> 1] >> 1) | (i & 1 ? (len >> 1) : 0);
	for (int i = 1; i < len; i++)
		if (i < r[i]) swap(a[i], a[r[i]]);
	for (int n = 1; n < len; n = n << 1) {
		LL wn = qpow(3, (p - 1) / (n << 1));
		for (int i = 0; i < len; i += n << 1) {
			LL w = 1;
			for (int j = 0; j < n; j++) {
				LL x = a[i + j], y = a[i + j + n] * w % p;
				a[i + j] = (x + y) % p;
				a[i + j + n] = (x - y + p) % p;
				w = w * wn % p;
			}
		}
	}
	if (op != 1) {
		reverse(a + 1, a + len);
		LL inv = qpow(len, p - 2);
		for (int i = 0; i < len; i++) a[i] = a[i] * inv % p;
	}
}

LL a[N], b[N];

LL m;
int n, k;
char S[N];

LL fac[N], inv[N];
LL C(int n, int m) {return fac[n] * inv[m] % p * inv[n - m] % p;}

int main() {
	fac[0] = inv[0] = inv[1] = 1;
	for (int i = 1; i <= 1000000; i++) fac[i] = fac[i - 1] * i % p;
	for (int i = 2; i <= 1000000; i++) inv[i] = qpow(i, p - 2) * inv[i - 1] % p;
	
	scanf("%d %lld %s", &n, &m, S);
	for (int i = 0; i < n; i++) k += S[i] == '1';
	
	for (int i = 0; i <= k; i++) a[i] = (i & 1 ? -1 : 1) * C(k, i);
	for (int i = 0; i <= n - k; i++) b[i] = C(n - k, i);
	
	const int R = 524288;
	NTT(R, a, 1), NTT(R, b, 1);
	for (int i = 0; i <= R; i++) a[i] = a[i] * b[i] % p;
	NTT(R, a, -1);
	
	LL ans = 0;
	for (int i = 0; i <= n; i++) ans += qpow(n - 2 * i, m) * a[i] % p;
	ans = ans % p * qpow(qpow(2, p - 2), n) % p;
	printf("%lld\n", (ans % p + p) % p);
	
	return 0;
}
