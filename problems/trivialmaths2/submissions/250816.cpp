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
int M, PHI;

int dv(int a, int b) {
	int r = 1, c = PHI - 1;
	while (c) {
		if (c & 1) r = r * (ll)b % M;
		b = b * (ll)b % M;
		c /= 2;
	}
	return a * (ll)r % M;
}

void compute_phi()
{
	int cur = M;
	PHI = M;
	for (int d = 2; d * d <= cur; d++)
	{
		if (cur % d == 0)
		{
			while (cur % d == 0)
			{
				cur /= d;
			}
			PHI /= d;
			PHI *= (d - 1);
		}
	}
	if (cur > 1)
	{
		int d = cur;
		PHI /= d;
		PHI *= (d - 1);
	}
}

signed main()
{
#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif
	/*{
		int a, b;
		cin >> a >> b;
		cout << a % b << "\n";
		exit(0);
	}*/

	int n, q;
	unsigned int s;
	cin >> n >> q >> M >> s;
	vector<int> divis;
	{
		int cur = M;
		for (int d = 2; d * d <= cur; d++)
		{
			if (cur % d == 0)
			{
				while (cur % d == 0)
				{
					cur /= d;
				}
				divis.push_back(d);
			}
		}
		if (cur > 1)
		{
			divis.push_back(cur);
		}
	}
	compute_phi();
	vector<int> a(n);
	for (auto& x : a)
	{
		cin >> x;
	}
	vector<int> gustav(n + 1, 0), gustavinv(n + 1, 0);
	vector<vector<int>> prei((int)divis.size(), vector<int>(n + 1, 0));
	vector<int> ze(n + 1, 0);
	gustav[0] = 1;
	gustavinv[0] = 1;
	for (int i = 0; i < n; i++)
	{
		ze[i + 1] = ze[i] + (a[i] == 0);
		if (a[i] == 0) continue;
		for (int j = 0; j < (int)divis.size(); j++) prei[j][i + 1] = prei[j][i];
		gustav[i + 1] = gustav[i];
		gustavinv[i + 1] = gustavinv[i];
		int x = abs(a[i]);
		int done = 0;
		int sgn = ((a[i] > 0) ? (+1) : (-1));
		//continue;
		for (int j = 0; j < (int)divis.size(); j++)
		{
			done++;
			while (x % divis[j] == 0)
			{
				x /= divis[j];
				done++;
				prei[j][i + 1] += sgn;
			}
		}
		assert(done <= 60);
		int y = dv(1, x);
		if (sgn == +1)
		{
			gustav[i + 1] = gustav[i + 1] * (ll)x % M;
			gustavinv[i + 1] = gustavinv[i + 1] * (ll)y % M;
		}
		else
		{
			gustav[i + 1] = gustav[i + 1] * (ll)y % M;
			gustavinv[i + 1] = gustavinv[i + 1] * (ll)x % M;
		}
	}
	vector<vector<int>> prec((int)divis.size());
	for (int i = 0; i < (int)divis.size(); i++)
	{
		int mx = 0, mn = 0;
		for (int j = 0; j <= n; j++) mx = max(mx, prei[i][j]), mn = min(mn, prei[i][j]);
		prec[i].resize(mx - mn + 7);
		prec[i][0] = 1;
		for (int j = 1; j < (int)prec[i].size(); j++) prec[i][j] = prec[i][j - 1] * (ll)divis[i] % M;
	}
	mt19937 rng(s);
	for (int iq = 0; iq < q; iq++)
	{
		unsigned int __l = rng(), __r = rng();
		int l = __l % n;
		int r = __r % n;
		if (l > r) swap(l, r);
		if (ze[r + 1] - ze[l] >= 1)
		{
			cout << "0\n";
			continue;
		}
		bool fail = 0;
		for (int i = 0; i < (int)divis.size(); i++)
		{
			if (prei[i][r + 1] - prei[i][l] < 0) 
			{
				fail = 1;
				break;
			}
		}
		if (fail)
		{
			cout << "-1\n";
			continue;
		}
		int sol = gustav[r + 1] * (ll)gustavinv[l] % M;
		for (int i = 0; i < (int)divis.size(); i++)
		{
			sol = sol * (ll)prec[i][prei[i][r + 1] - prei[i][l]] % M;
		}
		cout << sol << "\n";
	}

	return 0;
}
