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
#include <cstring>
#include <numeric>

using namespace std;

typedef long long ll;
const int M = 998244353;
const int FACTN = 2000000 + 7;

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

int add(int a, int b, int c, int d, int e) {
	return add(add(a, b, c, d), e);
}

int mul(int a, int b, int c, int d, int e) {
	return mul(mul(a, b, c, d), e);
}

int add(int a, int b, int c, int d, int e, int f) {
	return add(add(a, b, c, d, e), f);
}

int mul(int a, int b, int c, int d, int e, int f) {
	return mul(mul(a, b, c, d, e), f);
}

int add(int a, int b, int c, int d, int e, int f, int g) {
	return add(add(a, b, c, d, e, f), g);
}

int mul(int a, int b, int c, int d, int e, int f, int g) {
	return mul(mul(a, b, c, d, e, f), g);
}

int add(int a, int b, int c, int d, int e, int f, int g, int h) {
	return add(add(a, b, c, d, e, f, g), h);
}

int mul(int a, int b, int c, int d, int e, int f, int g, int h) {
	return mul(mul(a, b, c, d, e, f, g), h);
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

void dvup(int& a, int b) {
	a = dv(a, b);
}

int fact[FACTN], ifact[FACTN];

void computeFACT() {
	fact[0] = 1;
	for (int i = 1; i < FACTN; i++) fact[i] = mul(fact[i - 1], i);
	ifact[FACTN - 1] = dv(1, fact[FACTN - 1]);
	for (int i = FACTN - 2; i >= 0; i--) ifact[i] = mul(ifact[i + 1], i + 1);
}

int getCOMB(int n, int k) {
	return mul(fact[n], mul(ifact[k], ifact[n - k]));
}

signed main()
{
#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

	int k, h;
	cin >> k >> h;
	int prod = 1;
	vector<int> d(k);
	for (int i = 0; i < k; i++)
	{
		cin >> d[i];
		prod *= d[i];
	}
	vector<int> p(prod);
	for (int i = 0; i < prod; i++)
	{
		cin >> p[i];
	}
	vector<int> pr(k);
	int cur = 1;
	for (int i = 0; i < k; i++)
	{
		pr[i] = cur;
		cur *= d[i];
	}
	auto get = [&](int i, int j)
	{
		return (i / pr[j]) % d[j];
	};
	for (int bit = 0; bit < k; bit++)
	{
		for (int i = 0; i < prod; i++)
		{
			if (get(i, bit))
			{
				int val = i;
				int produs = pr[bit];
				val -= produs;
				assert(val >= 0);
				addup(p[i], p[val]);
			}
		}
	}
	for (int i = 0; i < prod; i++)
	{
		p[i] = pw(p[i], h);
	}
	for (int bit = k - 1; bit >= 0; bit--)
	{
		for (int i = prod - 1; i >= 0; i--)
		{
			if (get(i, bit))
			{
				int val = i;
				int produs = pr[bit];
				val -= produs;
				assert(val >= 0);
				addup(p[i], -p[val]);
			}
		}
	}
	for (int i = 0; i < prod; i++)
	{
		cout << p[i] << " ";
	}
	cout << "\n";
	return 0;
}