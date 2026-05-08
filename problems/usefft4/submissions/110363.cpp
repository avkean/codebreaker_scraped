// failed attempt. 

#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

const int N = 2519424 + 1000;
const double pi = 2 * acos(-1);

struct Complex {
	ld x, y;
	Complex (ld _x = 0, ld _y = 0) {
		x = _x; y = _y;
	}
	Complex operator + (Complex o) {
		return (Complex){x + o.x, y + o.y};
	}
	Complex operator - (Complex o) {
		return (Complex){x - o.x, y - o.y};
	}
	Complex operator * (Complex o) {
		return (Complex){x * o.x - y * o.y, x * o.y + y * o.x};
	}
} a[N];

int op;

void fft(Complex *a, int n) {
	if (n <= 1) {
		return ;
	}
	if (n % 2 == 0) {
		int l = n / 2;
		Complex a0[l], a1[l];
		for (int i = 0; i < l; i++) {
			a0[i] = a[i * 2];
			a1[i] = a[i * 2 + 1];
		}
		fft(a0, l);
		fft(a1, l);
		for (int k = 0; k < l; k++) {
			a1[k] = a1[k] * (Complex){cos(k * pi / n), op * sin(k * pi / n)};
			a[k] = a0[k] + a1[k];
			a[l + k] = a0[k] - a1[k];
		}
	} else if (n % 3 == 0) {
		int l = n / 3;
		Complex a0[l], a1[l], a2[l];
		for (int i = 0; i < l; i++) {
			a0[i] = a[i * 3];
			a1[i] = a[i * 3 + 1];
			a2[i] = a[i * 3 + 2];
		}
		fft(a0, l);
		fft(a1, l);
		fft(a2, l);
		Complex w =  (Complex){1, 0};
		Complex wn = (Complex){cos(pi / n), op * sin(pi / n)};
		Complex w31 = (Complex){cos(pi / 3), op * sin(pi / 3)};
		Complex w32 = w31 * w31;
		for (int k = 0; k < l; k++) {
			a1[k] = a1[k] * w;
			a2[k] = a2[k] * w * w;
			w = w * wn;
			a[k] = a0[k] + a1[k] + a2[k];
			a[l + k] = a0[k] + a1[k] * w31 + a2[k] * w32;
			a[2 * l + k] = a0[k] + a1[k] * w32 + a2[k] * w31;
		}
	}
}

const int L = 100000;
const int l = 2519424;

int n, q;
int v[L];
long long res[L + 5];

int main() {
	for (int i = 0; i < L; i++) {
		int j = i;
		for (int k = 0; k < 5; k++) {
			v[i] = v[i] * 19 + j % 10;
			j /= 10;
		}
	}
	scanf("%d %d", &n, &q);
	while (n--) {
		int x;
		scanf("%d", &x);
		a[v[x]].x++;
	}
	op = 1;
	fft(a, l);
	for (int i = 0; i <= l; i++) a[i] = a[i] * a[i];
	op = -1;
	fft(a, l);
	for (int i = 0; i < L; i++) {
		res[i] = a[v[i]].x / l + 0.5;
	}
	while (q--) {
		int x;
		scanf("%d", &x);
		printf("%lld\n", res[x]);
	}
	return 0;
}
