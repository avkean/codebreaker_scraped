#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef vector <LL> vi;
const int N = 105;

int n, p;

vi a[N];

LL reduce(LL x) {
	return (x % p + p) % p;
}

void exgcd(LL a, LL b, LL &x, LL &y) {
    if (!b) x = 1, y = 0;
    else exgcd(b, a % b, y, x), y = reduce(y - a / b * x);
}

vi operator + (vi a, vi b) {
	vi ans(n, 0);
	for (int i = 0; i < n; i++) ans[i] = reduce(a[i] + b[i]);
	return ans;
}

vi operator - (vi a, vi b) {
	vi ans(n, 0);
	for (int i = 0; i < n; i++) ans[i] = reduce(a[i] - b[i]);
	return ans;
}

vi operator * (vi a, LL b) {
	vi ans(n, 0);
	for (int i = 0; i < n; i++) ans[i] = reduce(a[i] * b);
	return ans;
}

void Add(vi v) {
	for (int i = 0; i < n; i++) {
		if (v[i] == 0) {
			
		} else if (a[i][i] == 0) {
			LL s, t; exgcd(v[i], p, s, t);
			a[i] = v * s;
			v = v * (p / a[i][i]);
		} else if (v[i] % a[i][i] == 0) {
			v = v - a[i] * (v[i] / a[i][i]);
		} else {
			vi w = a[i];
			LL s, t; exgcd(v[i], w[i], s, t);
			a[i] = v * s + w * t;
			v = v - a[i] * (v[i] / a[i][i]);
			w = w - a[i] * (w[i] / a[i][i]);
			Add(w);
		}
	}
}

int Check(vi v) {
	for (int i = 0; i < n; i++) {
		if (a[i][i] != 0 && v[i] % a[i][i] == 0) {
			v = v - a[i] * (v[i] / a[i][i]);
		}
		if (v[i] != 0) {
			return 0;
		}
	}
	return 1;
}

vi Max() {
	vi v(n, 0);
	for (int i = 0; i < n; i++) {
		if (a[i][i] != 0) {
			LL r = (p - 1 - v[i]) / a[i][i];
			v = v + a[i] * r;
		}
	}
	return v;
}

int Count() {
	LL ans = 1;
	for (int i = 0; i < n; i++) {
		if (a[i][i] != 0) {
			ans = ans * (p / a[i][i]) % 998244353;
		}
	}
	return ans;
}

int main() {
	int q;
	scanf("%d %d %d", &q, &n, &p);
	for (int i = 0; i < n; i++) {
		a[i] = vi(n, 0);
	}
	while (q--) {
		int op;
		scanf("%d", &op);
		if (op == 1) {
			vi v;
			for (int i = 0; i < n; i++) {
				int x;
				scanf("%d", &x);
				v.push_back(x);
			}
			Add(v);
		} else if (op == 2) {
			vi v;
			for (int i = 0; i < n; i++) {
				int x;
				scanf("%d", &x);
				v.push_back(x);
			}
			printf("%d\n", Check(v));
		} else if (op == 3) {
			vi v = Max();
			for (int i = 0; i < n; i++) {
				printf("%lld ", v[i]);
			}
			printf("\n");
		} else if (op == 4) {
			printf("%d\n", Count());
		}
	}
	return 0;
}
