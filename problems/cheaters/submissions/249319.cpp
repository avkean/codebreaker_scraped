#include <cmath>
#include <functional>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>
#include <map>
#include <cassert>
#include <list>
#include <time.h>
#include <math.h>
#include <random>
#include <deque>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <iomanip>
#include <bitset>
#include <sstream>
#include <chrono>
#include <complex>
#include <cstring>
#include <numeric>

using namespace std;

typedef long long ll;

const int M = 998244353;
const int FACTN = 1000000 + 7;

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

int comb(int n, int k) {
	return mul(fact[n], mul(ifact[k], ifact[n - k]));
}

const int N = 500000 + 7;
int n;
int type[N];
int frq[N];
int lastdouble;
int last[N];

int getcnt(int x, int y)
{
	map<int, int> mp;
	for (int i = 1; i <= x; i++) mp[type[i]]++;
	for (int i = y; i <= n; i++) mp[type[i]]++;
	int nr = 0;
	for (auto& it : mp) nr += (it.second >= 2);
	return nr;
}

int pz[N];

signed main()
{
	computeFACT();

#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

	cin >> n;
	for (int i = 1; i <= n; i++)
	{
		cin >> type[i];
	}
	int sol = 0;
	for (int iter = 1; iter <= 2; iter++)
	{
		for (int i = 1; i <= n; i++)
		{
			frq[i] = 0;
			last[type[i]] = i;
		}
		for (int i = n; i >= 1; i--)
		{
			frq[type[i]]++;
			if (frq[type[i]] == 2)
			{
				lastdouble = i;
				break;
			}
		}
		for (int i = 1; i <= n; i++)
		{
			frq[i] = 0;
		}
		for (int x = 0; x <= n + 1; x++)
		{
			pz[x] = -1;
		}
		int until = -1;
		for (int x = 0; x <= n + 1; x++)
		{
			if (x)
			{
				frq[type[x]]++;
				if (frq[type[x]] == 2)
				{
					break;
				}
				until = max(until, last[type[x]]);
			}
			pz[x] = max({ lastdouble, until, x + 1 }) + 1;
		}
		for (int x = 0; x <= n + 1; x++)
		{
			if (pz[x] == -1) continue;
			if (pz[x + 1] == -1)
			{
				for (int y = pz[x]; y <= n + 1; y++)
				{
					int cnt1 = x;
					int cnt2 = n + 1 - y;
					addup(sol, mul(cnt1 + cnt2 + 1, dv(comb(cnt1 + cnt2, cnt1), pw(2, cnt1 + cnt2 + 1))));
				}
				continue;
			}
			for (int y = pz[x]; y <= pz[x + 1] - 1; y++)
			{
				int cnt1 = x;
				int cnt2 = n + 1 - y;
				addup(sol, mul(cnt1 + cnt2 + 1, dv(comb(cnt1 + cnt2, cnt1), pw(2, cnt1 + cnt2 + 1))));
			}
		}
		reverse(type + 1, type + n + 1);
	}
	cout << sol << "\n";
	return 0;
}
