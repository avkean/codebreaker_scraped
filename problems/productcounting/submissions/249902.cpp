#include <cmath>
#include <functional>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cassert>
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
#include <chrono>
#include <complex>
#include <cstring>
#include <numeric>

using namespace std;

typedef long long ll;

const int M = 998244353;

int pw(int a, int b) {
	int r = 1;
	while (b) {
		if (b & 1) r = r * (ll)a % M;
		a = a * (ll)a % M;
		b /= 2;
	}
	return r;
}

int dv(int a, int b) {
	return a * (ll)pw(b, M - 2) % M;
}

#define int long long

signed main()
{
#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

	if (0)
	{
		for (int k = 1; k <= 1000; k++)
		{
			cout << "yeet " << k << "\n";
			vector<int> posi;
			vector<int> gustav;
			{
				int l = 1;
				while (l <= k)
				{
					int r = k / (k / l);
					assert(l <= r);
					assert(k / l == k / r);
					assert(k / l != k / (r + 1));
					gustav.push_back(r);
					posi.push_back(k / r);
					l = r + 1;
				}
				reverse(posi.begin(), posi.end());
				reverse(gustav.begin(), gustav.end());
			}
			for (int i = 0; i < (int)posi.size(); i++)
			{
				for (int j = 0; j < (int)posi.size(); j++)
				{
					bool ok = 1;
					if (gustav[i] > posi[j] || gustav[j] > posi[i]) ok = 0;
					for (int x = 1; x <= k; x++)
					{
						for (int y = 1; y <= k; y++)
						{
							if (k / x == posi[i] && k / y == posi[j])
							{
								if ((x * y <= k) != ok)
								{
									cout << "fuclk\n";
									exit(0);
								}
								assert((x * y <= k) == ok);
							}
						}
					}
				}
			}
			cout << "done " << k << "\n";
		}
		exit(0);
	}

	int n, q, k;
	cin >> n >> q >> k;
	vector<int> a(n);
	for (int i = 0; i < n; i++) cin >> a[i];
	vector<pair<int, int>> queries(q);
	vector < vector<pair<int, int>>> atl(n);
	for (int i = 0; i < q; i++)
	{
		cin >> queries[i].first >> queries[i].second;
		queries[i].first--;
		queries[i].second--;
		assert(0 <= queries[i].first && queries[i].first <= queries[i].second && queries[i].second < n);
		atl[queries[i].first].push_back({ queries[i].second, i });
	}
	vector<int> id(k + 1, -1), posi;
	vector<int> gustav;
	{
		int l = 1;
		while (l <= k)
		{
			int r = k / (k / l);
			assert(l <= r);
			assert(k / l == k / r);
			assert(k / l != k / (r + 1));
			gustav.push_back(r);
			posi.push_back(k / r);
			l = r + 1;
		}
		reverse(posi.begin(), posi.end());
		reverse(gustav.begin(), gustav.end());
		for (int i = 0; i < (int)posi.size(); i++)
		{
			id[posi[i]] = i;
		}
	}
	const int INV2 = dv(1, 2);

	auto join = [&](vector<int>& dp1, vector<int>& dp2, int nr1, int nr2)
	{
		int prod = nr1 * (ll)nr2 % M;
		int sol = 0;
		int j = (int)posi.size() - 1, e = 0;
		for (int i = 0; i < (int)posi.size(); i++)
		{
			while (j >= 0&&gustav[i]*(ll)gustav[j]<=k)
			{
				e += dp2[j--];
				e -= M * (e >= M);
			}
			sol = (sol + dp1[i] * (ll)e) % M;
		}
		sol = sol * (ll)prod % M;
		return sol;
	};
	auto add = [&](int x, vector<int>& dp, int& nr)
	{
		if (x == 1)
		{
			nr += nr;
			nr -= M * (nr >= M);
			return;
		}
		for (int j = 0; j < (int)posi.size(); j++)
		{
			if (x <= posi[j])
			{
				int loc = id[posi[j] / x];
				dp[loc] += dp[j];
				dp[loc] -= M * (dp[loc] >= M);
			}
		}
	};
	vector<int> ret(q);
	vector<vector<int>> memo(n, vector<int>((int)posi.size()));
	vector<int> nrs(n);
	int nr;
	function<void(int, int, vector<int>)> dnc = [&](int l, int r, vector<int> inds)
	{
		if (inds.empty()) return;
		int m = (l + r) / 2;
		vector<int> acum, lft, rgh;
		for (auto& i : inds)
		{
			if (queries[i].second < m)
			{
				lft.push_back(i);
				continue;
			}
			if (m < queries[i].first)
			{
				rgh.push_back(i);
				continue;
			}
			acum.push_back(i);
		}
		dnc(l, m - 1, lft);
		dnc(m + 1, r, rgh);
		if (acum.empty()) return;
		inds = acum;

		{
			vector<int> dp((int)posi.size(), 0);
			nr = 1;
			dp[id[k]] = 1;

			for (int i = m; i >= l; i--)
			{
				add(a[i], dp, nr);
				for (int j = 0; j < (int)posi.size(); j++) memo[i][j] = dp[j];
				nrs[i] = nr;
			}
		}

		{
			vector<int> dp((int)posi.size(), 0);
			nr = 1;
			dp[id[k]] = 1;

			for (int i = m + 1; i <= r; i++)
			{
				add(a[i], dp, nr);
				for (int j = 0; j < (int)posi.size(); j++) memo[i][j] = dp[j];
				nrs[i] = nr;
			}
		}

		for (auto& i : acum)
		{
			if (queries[i].second == m)
			{
				int sm = 0;
				for (int j = 0; j < (int)posi.size(); j++)
				{
					sm += memo[queries[i].first][j];
					sm -= M * (sm >= M);
				}
				ret[i] = sm * (ll)nrs[queries[i].first] % M;
				continue;
			}
			assert(l <= queries[i].first && queries[i].first <= m);
			assert(m + 1 <= queries[i].second && queries[i].second <= r);
			ret[i] = join(memo[queries[i].first], memo[queries[i].second], nrs[queries[i].first], nrs[queries[i].second]);
		}
	};
	vector<int> allinds;
	for (int i = 0; i < q; i++)
	{
		allinds.push_back(i);
	}
	dnc(0, n - 1, allinds);
	for (auto& r : ret)
	{
		cout << r << "\n";
	}
	return 0;
}
