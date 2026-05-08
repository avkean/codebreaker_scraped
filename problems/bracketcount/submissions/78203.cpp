/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 600005, B = 6942;
const int p = 998244353;

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

LL qpow(LL a, LL b) {
	LL ans = 1;
	while (b) {
		if (b & 1) ans = ans * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return ans;
}

int r[N];

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

void NTT(int len, LL *a, int op) {
	for (int i = 1; i < len; i++)
		r[i] = (r[i >> 1] >> 1) | (i & 1 ? (len >> 1) : 0);
	for (int i = 1; i < len; i++)
		if (i < r[i]) swap(a[i], a[r[i]]);
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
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
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
	if (op != 1) {
		reverse(a + 1, a + len);
		LL inv = qpow(len, p - 2);
		for (int i = 0; i < len; i++) a[i] = a[i] * inv % p;
	}
}

// ------

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

int n;
char s[N];
int F[2 * N];
LL g[N], h[N];
int cntA, cntB;

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

void solve(int len) {
	len = max(len, cntB + 1);
	int L = 1;
	while (L <= len) L *= 2;
	memset(h, 0, L * sizeof(long long));
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
	h[0] = 1;
	for (int i = 1; i <= cntB; i++) {
		h[i] = h[i - 1] * (cntB + 1 - i) % p * qpow(i, p - 2) % p;
	}
	NTT(L, h, 1);
	NTT(L, g, 1);
	for (int i = 0; i < L; i++) h[i] = g[i] * h[i] % p;
	NTT(L, h, -1);
	for (int i = 0; i < L; i++) g[i] = i - cntA >= 0 ? h[i - cntA] : 0;
}

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

int main() {
//	for (int i = 0; i < 100000; i++) s[i] = '?';
	scanf(" %s", s);
	n = strlen(s);
	if (n & 1) {
		printf("0\n");
		return 0;
	}

/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/

	int *f = F + n;
	f[0] = 1;
	g[0] = 1;
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
	for (int i = 0; i < n; i++) {
		if (s[i] == '(') {
			if (i & 1) {
				f--;
				*f = 0;
			} else {
				cntA++;
			}
		} else if (s[i] == ')') {
			if ((i & 1) ^ 1) {
				f++;
			} else {
				cntA--;
			}
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
		} else {
			if (i & 1) {
				f--;
				*f = 0;
				cntA--;
			}
			cntB++;
			int C = 2 * B;
			for (int j = 0; j <= C; j++) {
				f[j] += f[j + 1];
				if (f[j] >= p) f[j] -= p;
			}
		}
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
		if (i % B == 0) {
			int len = max(min(i, n - i) / 2, B) + B;
			solve(len);
			cntA = 0, cntB = 0;
			for (int j = B; j <= len; j++) f[j] = g[j];
			for (int j = 0; j <= B; j++) g[j] = f[j];
		}
	}
/*
         :clownthink:         :clown:             :clowncry:
    :weary:            :clownangry:            :plsno:
        :clown_pensive:         :crying_cat_face:
*/
	printf("%d\n", f[0]);
	return 0;
}
