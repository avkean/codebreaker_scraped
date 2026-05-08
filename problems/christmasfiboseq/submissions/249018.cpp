// https://atcoder.jp/contests/arc058/tasks/arc058_d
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
#include <cassert>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <iomanip>
#include <bitset>
#include <sstream>
#include <chrono>
#include <cstring>
#include <numeric>

using namespace std;

typedef long long ll;

ll f(ll b)
{
	return b * b - b - 1;
}

signed main()
{
#ifdef ONPC	
	FILE* stream;
	freopen_s(&stream, "input.txt", "r", stdin);
#else
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

	int n;
	cin >> n;
	vector<ll> a(n + 1), nr(n + 1, 1);
	for (int i = 1; i <= n; i++)
	{
		a[i] = f(i);
	}
	for (int i = 2; i <= n; i++)
	{
		if (a[i] == 1) continue;
		ll p = a[i];
		for (ll j = i; j <= n; j += p)
		{
			int cur = 0;
			while (a[j] % p == 0) a[j] /= p, cur++;
			nr[j] *= (cur + 1);
		}
	}
	ll sol = 0;
	for (int i = 1; i <= n; i++) sol += nr[i];
	cout << sol << "\n";
	return 0;
}
