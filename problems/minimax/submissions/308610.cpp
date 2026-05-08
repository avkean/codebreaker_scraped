#include <algorithm>
#include <cstdio>
#include <numeric>
#include <queue>
using namespace std;

const int MAX_N = 1e5;
int sparse_table[17][MAX_N];

vector<int> left, right;
int leftmost(int x) {
	if (left[x] == x) return x;
	return left[x] = leftmost(left[x]);
}
int rightmost(int x) {
	if (right[x] == x) return x;
	return right[x] = rightmost(right[x]);
}
int main() {
	int n, m, q;
	scanf("%d%d%d", &n, &m, &q);
	vector<tuple<int, int, int>> edges(m);
	for (auto &[w, u, v] : edges) scanf("%d%d%d", &u, &v, &w);
	sort(edges.begin(), edges.end());
	left.resize(n);
	iota(left.begin(), left.end(), 0);
	right = left;
	vector<pair<int, int>> next(n, {-1, -1});
	vector<int> prev(n, -1);
	for (auto [w, u, v] : edges) {
		if (leftmost(u) == leftmost(v)) continue;
		u = leftmost(u);
		v = rightmost(v);
		prev[u] = v;
		next[v] = {u, w};
		left[u] = v;
		right[v] = u;
	}
	int start = min_element(prev.begin(), prev.end()) - prev.begin();
	vector<int> mapper(n);
	int N = n - 1;
	vector<int> value(N);
	for (int i = start, j = 0; i != -1; i = next[i].first, ++j) {
		mapper[i] = j;
		if (j < N) value[j] = next[i].second;
	}
	copy(value.begin(), value.end(), sparse_table[0]);
	for (int j = 0; j + 1 < 17; ++j) for (int i = 0; i + (1 << j + 1) <= N; ++i)
		sparse_table[j + 1][i] = max(sparse_table[j][i], sparse_table[j][i + (1 << j)]);
	int a, b, c;
	scanf("%d%d%d", &a, &b, &c);
	long long total = 0;
	while (q--) {
		int s = a % n;
		a = ((long long) a * b + c) % 998244353;
		int d = a % n;
		a = ((long long) a * b + c) % 998244353;
		if (s == d) continue;
		s = mapper[s];
		d = mapper[d];
		if (s > d) swap(s, d);
		int w = 31 - __builtin_clz(d - s);
		total += max(sparse_table[w][s], sparse_table[w][d - (1 << w)]);
	}
	printf("%lld\n", total % 998244353);
}