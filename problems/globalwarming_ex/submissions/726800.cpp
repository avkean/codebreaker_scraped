#if 1
#include <bits/stdc++.h>
#endif
#include <climits>
#include <iostream>
#include <vector>
#include <utility>
#include <fstream>
#include <queue>
using namespace std;
#define int long long

int numC;
vector<int> p, rankk;

int fin(int n) {
	if (p[n] == n) return n;
	return p[n] = fin(p[n]);
}

void join(int a, int b) {
	a = fin(a);
	b = fin(b);
	if (a == b) return;
	if (rankk[a] < rankk[b]) swap(a, b);
	p[b] = a;
	rankk[a] = max(rankk[a], rankk[b] + 1);
	numC--;
}

signed main() {
	//ifstream cin("in");
	int H, W;
	cin >> H >> W;
	int N = H * W, x, prev = INT_MAX, ans = 0, cnt = 0;
	numC = N;
	for (int i = 0; i < N; i++) p.push_back(i);
	rankk = vector<int>(N, 1);
	vector<pair<int, int>> X;
	bitset<1000000> bs;
	for (int i = 0; i < N; i++) {
		cin >> x;
		X.push_back({x, i});
	}
	sort(X.begin(), X.end(), greater<pair<int, int>>());
	for (auto& i : X) {
		if (prev != i.first) {
			prev = i.first;
			ans = max(ans, numC - N + cnt);
		}
		cnt++;
		if (i.second >= W && bs[i.second - W]) join(i.second - W, i.second);
		if (i.second < N - W && bs[i.second + W]) join(i.second, i.second + W);
		if (i.second % W && bs[i.second - 1]) join(i.second - 1, i.second);
		if (i.second % W != W - 1 && bs[i.second + 1]) join(i.second, i.second + 1);
		bs[i.second] = 1;
	}
	ans = max(ans, numC - N + cnt);
	cout << ans << '\n';
}