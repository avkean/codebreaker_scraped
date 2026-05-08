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

signed main()
{

#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

	int n, q;
	cin >> n >> q;
	vector<int> a, b;
	int k = 128;
	vector<int> bucket(n), last(n), first(n);
	for (int i = 0; i < n; i++)
	{
		bucket[i] = i / k;
		last[bucket[i]] = i;
	}
	for (int i = n - 1; i >= 0; i--) first[bucket[i]] = i;
	vector<vector<int>> sum(2, vector<int>(n, 0)), lazy(2, vector<int>(n, 0)), cnt(2, vector<int>(n, 0));
	vector<vector<vector<int>>> fu(2, vector<vector<int>>(2, vector<int>(n, 0)));
	for (int i = 0; i <= n / 2 - 1; i++)
	{
		int x;
		cin >> x;
		x ^= 1;
		a.push_back(x);
	}
	for (int j = n / 2; j < n; j++)
	{
		int x;
		cin >> x;
		x ^= 1;
		b.push_back(x);
	}
	for (int i = 0; i < (int)a.size(); i++) sum[0][bucket[i]] += a[i], cnt[0][bucket[i]]++;
	for (int i = 0; i < (int)b.size(); i++) sum[1][bucket[i]] += b[i], cnt[1][bucket[i]]++;
	{
		for (int bid = bucket[0]; bid <= bucket[n / 2 - 1]; bid++)
		{
			for (int x = 0; x <= 1; x++) for (int y = 0; y <= 1; y++)
			{
				fu[x][y][bid] = 0;
				int c = 0;
				for (int i = first[bid]; i <= n / 2 - 1 && i <= last[bid]; i++)
				{
					c += (b[i] == x);
					fu[x][y][bid] += (a[i] == y) * c;
				}
			}
		}
	}
	auto reconst = [&](int bid)
	{
		assert(lazy[1][bid] == 0);
		assert(lazy[0][bid] == 0);
		for (int x = 0; x <= 1; x++) for (int y = 0; y <= 1; y++)
		{
			fu[x][y][bid] = 0;
			int c = 0;
			for (int i = first[bid]; i <= n / 2 - 1 && i <= last[bid]; i++)
			{
				c += (b[i] == x);
				fu[x][y][bid] += (a[i] == y) * c;
			}
		}
	};
	function<void(int, int)> unpack = [&](int tp, int bid)
	{
		if (lazy[tp][bid] == 0) return;

		sum[tp][bid] = 0;
		if (tp == 0)
		{
			for (int j = first[bid]; j <= last[bid] && j < (int)a.size(); j++)
			{
				a[j] ^= 1;
				sum[tp][bid] += a[j];
			}
		}
		else
		{
			for (int j = first[bid]; j <= last[bid] && j < (int)b.size(); j++)
			{
				b[j] ^= 1;
				sum[tp][bid] += b[j];
			}
		}
		lazy[tp][bid] = 0;

	};
	//cout << " : " << (int)a.size() << " vs " << (int)b.size() << "\n";
	auto get = [&]()
	{
		ll sol = 0;
		ll cur = 0;

		//for (int i = 0; i <= n / 2 - 1; i++)
		//{
		//	for (int j = i; j <= n / 2 - 1; j++)
		//	{
		//		continue;
		//		if (bucket[i] == bucket[j])
		//			if (b[i] ^ lazy[1][bucket[i]])
		//			{
		//				if (a[j] ^ lazy[0][bucket[j]])
		//				{
		//					sol++;
		//				}
		//			}
		//	}
		//}
		for (int bid = bucket[0]; bid <= bucket[n / 2 - 1]; bid++)
		{
			//cout << " : " << lazy[bid][1] << " " << lazy[bid][0] << "\n";
			sol += fu[1 ^ lazy[1][bid]][1 ^ lazy[0][bid]][bid];
			sol += sum[0][bid] * cur;
			cur += sum[1][bid];
		}
		if (n % 2 == 1 && (b[0] ^ lazy[1][bucket[0]]))
		{
			for (int bid = bucket[0]; bid <= bucket[(int)a.size() - 1]; bid++)
			{
				sol -= sum[0][bid];
			}
		}
		return sol;
	};
	auto toga = [&](int l, int r)
	{
		if (bucket[l] == bucket[r])
		{
			unpack(0, bucket[l]);
			unpack(1, bucket[l]);
			for (int j = l; j <= r; j++) sum[0][bucket[l]] -= a[j], a[j] ^= 1, sum[0][bucket[l]] += a[j];
			reconst(bucket[l]);
		}
		else
		{
			unpack(0, bucket[l]);
			unpack(1, bucket[l]);

			unpack(0, bucket[r]);
			unpack(1, bucket[r]);
			for (int j = l; j <= last[bucket[l]]; j++) sum[0][bucket[l]] -= a[j], a[j] ^= 1, sum[0][bucket[l]] += a[j];
			for (int j = first[bucket[r]]; j <= r; j++) sum[0][bucket[r]] -= a[j], a[j] ^= 1, sum[0][bucket[r]] += a[j];
			for (int bid = bucket[l] + 1; bid < bucket[r]; bid++)
			{
				lazy[0][bid] ^= 1;
				sum[0][bid] = cnt[0][bid] - sum[0][bid];
			}
			reconst(bucket[l]);
			reconst(bucket[r]);
		}
	};
	auto togb = [&](int l, int r)
	{
		if (bucket[l] == bucket[r])
		{
			unpack(0, bucket[l]);
			unpack(1, bucket[l]);

			unpack(0, bucket[r]);
			unpack(1, bucket[r]);
			for (int j = l; j <= r; j++) sum[1][bucket[l]] -= b[j], b[j] ^= 1, sum[1][bucket[l]] += b[j];
			reconst(bucket[l]);
		}
		else
		{

			unpack(0, bucket[l]);
			unpack(1, bucket[l]);

			unpack(0, bucket[r]);
			unpack(1, bucket[r]);
			for (int j = l; j <= last[bucket[l]]; j++) sum[1][bucket[l]] -= b[j], b[j] ^= 1, sum[1][bucket[l]] += b[j];
			for (int j = first[bucket[r]]; j <= r; j++) sum[1][bucket[r]] -= b[j], b[j] ^= 1, sum[1][bucket[r]] += b[j];
			for (int bid = bucket[l] + 1; bid < bucket[r]; bid++)
			{
				lazy[1][bid] ^= 1;
				sum[1][bid] = cnt[1][bid] - sum[1][bid];
			}
		}
		reconst(bucket[l]);
		reconst(bucket[r]);
	};
	cout << get() << "\n";
	for (int iq = 1; iq <= q; iq++)
	{
		int l, r;
		cin >> l >> r;
		l--;
		r--;
		if (l <= n / 2 - 1)
		{
			toga(l, min(r, n / 2 - 1));
		}
		if (n / 2 <= r)
		{
			togb(max(l, n / 2) - n / 2, r - n / 2);
		}
		cout << get() << "\n";
	}

	return 0;
}
