#include <cmath>
#include <functional>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>
#include <map>
#include <list>
#include <time.h>
#include <math.h>
#include <random>
#include <deque>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <iomanip>
#include <cassert>
#include <bitset>
#include <sstream>
#include <chrono>
#include <complex>
#include <cstring>
#include <numeric>

using namespace std;

typedef long long ll;
const int M = (int)1e9 + 7;
const int FACTN = 300000 + 7;

int add(int a, int b) {
	a += b;
	if (a >= M) return a - M;
	if (a < 0) return a + M;
	return a;
}

int mul(int a, int b) {
	return a * (ll)b % M;
}

int add(int a, int b, int c) {
	return add(add(a, b), c);
}

int mul(int a, int b, int c) {
	return mul(mul(a, b), c);
}

int add(int a, int b, int c, int d) {
	return add(add(a, b, c), d);
}

int mul(int a, int b, int c, int d) {
	return mul(mul(a, b, c), d);
}

int pw(int a, int b) {
	int r = 1;
	while (b) {
		if (b & 1) r = mul(r, a);
		a = mul(a, a);
		b /= 2;
	}
	return r;
}

int dv(int a, int b) {
	return mul(a, pw(b, M - 2));
}

void addup(int& a, int b) {
	a = add(a, b);
}

void mulup(int& a, int b) {
	a = mul(a, b);
}


int fact[FACTN], ifact[FACTN];

void computeFACT() {
	fact[0] = 1;
	for (int i = 1; i < FACTN; i++) fact[i] = mul(fact[i - 1], i);
	ifact[FACTN - 1] = dv(1, fact[FACTN - 1]);
	for (int i = FACTN - 2; i >= 0; i--) ifact[i] = mul(ifact[i + 1], i + 1);
}

int comb(int n, int k) {
	return mul(fact[n], mul(ifact[k], ifact[n - k]));
}


int f(int a, int b, int c)
{
	return mul(fact[a + b + c], ifact[a], ifact[b], ifact[c]);
}


signed main()
{
	computeFACT();

#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

	int T;
	cin >> T;
	while (T--)
	{
		int n, k;
		cin >> n >> k;
		vector<int> ways(n + 1, 0);
		for (int aleg = 1; aleg <= n; aleg++)
		{
			int sgn;
			if (aleg % 2 == 0) sgn = +1; else sgn = add(0, -1);
			int newlen = n - (k - 1) * aleg;
			if (newlen < 0) continue;
			for (int c1 = aleg; c1 <= newlen; c1++)
			{
				int cnt = c1 + (k - 1) * aleg;
				int c1yes = aleg;
				int c1no = c1 - aleg;
				int c0 = newlen - c1 + 1 - c1yes;
				if (c0 < 0) continue;
				int coef = f(c1yes, c1no, c0);
				if (c1no >= 1)
				{
					addup(coef, -f(c1yes, c1no - 1, c0));
				}
				addup(ways[cnt], mul(coef, sgn));
			}
		}
		int sol = 1;
		for (int j = 1; j <= n; j++)
		{
			ways[j] = add(ways[j], comb(n, j));
			addup(sol, dv(ways[j], comb(n, j)));
		}
		cout << sol << "\n";
	}

	return 0;
}
