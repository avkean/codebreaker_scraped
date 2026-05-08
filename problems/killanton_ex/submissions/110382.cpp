// simulated annealing :clown:

#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 1000005;

int n;
char s[N];

int c[30];
LL w[30][30];

LL Ans = 0;
int P[30];

LL ans = 0;
int p[30];

typedef unsigned long long ll;

ll randll() {
	static ll x = time(0);
	x ^= x >> 12;
	x ^= x << 25;
	x ^= x >> 27;
	return x * 0x2545F4914F6CDD1D;
}

void solve() {
	double t = 1e7;
	while (t > 1e-9) {
		int i = rand() % 26, j = rand() % 26;
		if (i == j) continue ;
		if (i > j) swap(i, j);
		LL nxt = ans;
		for (int k = i; k <= j; k++) nxt -= w[p[i]][p[k]] + w[p[k]][p[j]];
		swap(p[i], p[j]);
		for (int k = i; k <= j; k++) nxt += w[p[i]][p[k]] + w[p[k]][p[j]];
		swap(p[i], p[j]);
		if (nxt <= ans || randll() <= exp(-(nxt - ans) / t) * ULLONG_MAX) {
			swap(p[i], p[j]);
		}
		t *= 0.99999;
	}
}

int main() {
	scanf("%s", s);
	n = strlen(s);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < 26; j++)
			w[j][s[i] - 'A'] += c[j];
		c[s[i] - 'A']++;
	}
	
	for (int i = 0; i < 26; i++) {
		P[i] = i;
	}
	
	for (int t = 1; t <= 5; t++) {
		ans = 0;
		
		for (int i = 0; i < 26; i++) p[i] = i;
		random_shuffle(p, p + 26);
		
		for (int i = 0; i < 26; i++)
			for (int j = i + 1; j < 26; j++)
				ans += w[p[i]][p[j]];
		
		solve();
		
		if (Ans <= ans) {
			Ans = ans;
			for (int i = 0; i < 26; i++) P[i] = p[i];
		}
	}
	
	for (int i = 0; i < 26; i++) {
		int j = P[i];
		while (c[j]--) putchar('A' + j);
	}
	
	return 0;
}
