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
#include <bitset>
#include <sstream>
#include <cassert>
#include <chrono>
#include <complex>
#include <cstring>
#include <numeric>

using namespace std;


typedef long long ll;

mt19937 rng(228);

struct T
{
	ll s1;
	ll s2;
	int times;
};

T operator + (T a, T b)
{
	ll s1 = a.s1 + b.s1;
	ll s2 = a.s2 + b.s2 + a.s1 * b.times;
	int times = a.times + b.times;
	return { s1, s2, times };
}

void solve_task()
{
	int q, n = 0;
	cin >> q;

	vector<ll> aib2(q + 7, 0);

	auto add2 = [&](int i, ll val)
	{
		while (i < (int)aib2.size()) aib2[i] += val, i += i & (-i);
	};

	auto get2 = [&](int i)
	{
		ll sol = 0;
		while (i)
		{
			sol += aib2[i];
			i -= i & (-i);
		}
		return sol;
	};

	
	vector<ll> aib(q + 7, 0);

	auto add = [&](int i, ll val)
	{
		i = q + 3 - i;
		while (i < (int)aib.size()) aib[i] += val, i += i & (-i);
	};

	auto get = [&](int i)
	{
		i = q + 3 - i;
		ll sol = 0;
		while (i)
		{
			sol += aib[i];
			i -= i & (-i);
		}
		return sol;
	};

	vector<int> par, h, val, fail, nr;
	vector<vector<pair<int, T>>> dt;

	auto baga = [&](int pops, int what)
	{
		if (n == 0)
		{
			assert(pops == -1);
			assert(what == 0);
			par.push_back(pops);
			h.push_back((int)1e9 + 7);
			val.push_back(what);
			fail.push_back(pops);
			nr.push_back(0);
			dt.push_back({});
			n++;


			assert(n == (int)par.size());
			assert(n == (int)h.size());
			assert(n == (int)val.size());
			assert(n == (int)fail.size());
			assert(n == (int)nr.size());
			assert(n == (int)dt.size());
			return;
		}
		assert(n >= 1);
		assert(0 <= pops && pops < n);

		par.push_back(pops);
		h.push_back(0);
		val.push_back(what);
		fail.push_back(pops);
		nr.push_back(1);
		dt.push_back({});
		n++;

		while (rng() % 2 == 0) h.back()++;


		assert(n == (int)par.size());
		assert(n == (int)h.size());
		assert(n == (int)val.size());
		assert(n == (int)fail.size());
		assert(n == (int)nr.size());
		assert(n == (int)dt.size());


		while (h[fail.back()] <= h.back())
		{
			fail.back() = par[fail.back()];
			nr.back()++;
		}

		vector<int> noduri;
		int cur = n - 1;

		for (int j = 1; j <= nr.back(); j++)
		{
			noduri.push_back(cur);
			cur = par[cur];
		}

		sort(noduri.begin(), noduri.end(), [&](int i, int j) {return val[i] < val[j]; });
		
		ll s1 = 0, s2 = 0;
		int times = 0;

		for (auto& nod : noduri)
		{
			s1 += val[nod];
			add(nod + 1, val[nod]);
			s2 += get(nod + 1) + val[nod] * (ll)get2(nod + 1);
			add2(nod + 1, +1);
			//cout << ": " << nod << ", " << val[nod] << ", " << s2 << ", extra = " << get(nod + 1) << "\n";
			times++;
			dt.back().push_back({ nod, {s1, s2, times} });
		}
		//cout << "--------------------\n";
		for (auto& nod : noduri)
		{
			add2(nod + 1, -1);
			add(nod + 1, -val[nod]);
		}

	};

	baga(-1, 0);
	h[0] = (int)1e9 + 7;

	for (int iq = 1; iq <= q; iq++)
	{
		int type, a, b;
		cin >> type >> a >> b;
		assert(type == 1 || type == 2);
		assert(0 <= a && a < n);
		if (type == 1)
		{
			baga(a, b);
		}
		else
		{
			b--;
			assert(type == 2);
			T it = { 0, 0, 0 };
			while (a)
			{
				T su2 = { 0, 0, 0 };
				int e = fail[a], times = nr[a];
				int l = 0, r = (int)dt[a].size() - 1;
				while (l <= r)
				{
					int m = (l + r) / 2;
					if (val[dt[a][m].first] <= b)
					{
						su2 = dt[a][m].second;
						l = m + 1;
					}
					else
					{
						r = m - 1;
					}
				}
				it = it + su2;
				a = e;
			}
			cout << it.s2 << "\n";
		}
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

	solve_task();
	exit(0);

	const int N = (int)1e5 + 7;
	for (int tc = 1; 1; tc++)
	{
		int cur = N, s = 0;
		vector<int> h(N + 1, 0), to(N + 1, 0);
		h[0] = (int)1e9 + 7;
		int cover = 0;
		for (int i = 1; i <= N; i++)
		{
			h[i] = 1;
			while (rng() % 2 == 0) h[i]++;
			to[i] = i - 1;
			while (h[to[i]] < h[i]) to[i]--, cover++;
		}
		while (cur)
		{
			s++;
			cur = to[cur];
		}
		cout << " : " << s << ", cover = " << cover << "\n";
		if (tc == 100) break;
	}
	exit(0);
	vector<long double> e(N, 0);
	for (int i = 1; i < N; i++)
	{
		vector<pair<int, long double>> probs;
		int l = 1;
		long double prob = 0.5;
		while (l <= i)
		{
			probs.push_back({ l, prob });
			prob *= 0.5;
			l *= 2;
		}
		long double sprobs = 0;
		for (auto& it : probs) sprobs += it.second;
		probs.back().second += 1 - sprobs;
		assert(sprobs <= 1);
		for (auto& it : probs)
		{
			e[i] += e[i - it.first] * it.second;
		}
		e[i]++;
		if (i % 10 == 0)
		{
			cout << i << " : " << e[i] << "\n";
		}
	}
	return 0;
}
