#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int n, q;
char s[N], t[N];

int x[N], y[N], v[N], cnt[N];
map < pair <int, int>, int > r;

int main() {
	scanf("%d %d %s %s", &n, &q, s, t);
	for (int i = 0; i < n; i++) {
		x[i] = i;
		y[i] = 0;
		if (i - 1 >= 0) v[i - 1]++;
		if (i + 1 < n)  v[i + 1]++;
		r[make_pair(x[i], y[i])] = i;
	}
	
	int cur = 0;
	for (int i = 0; i < q; i++) {
		cur--;
		if (cur == -1) cur = n - 1;
		
		r.erase(make_pair(x[cur], y[cur]));
		for (int d = 0; d < 4; d++) {
			auto p = make_pair(x[cur] + dx[d], y[cur] + dy[d]);
			if (r.count(p)) v[r[p]]--, v[cur]--;
		}
		
		x[cur] = x[(cur + 1) % n];
		y[cur] = y[(cur + 1) % n];
		if (s[i] == 'L') x[cur]--;
		if (s[i] == 'R') x[cur]++;
		if (s[i] == 'D') y[cur]--;
		if (s[i] == 'U') y[cur]++;
		
		r[make_pair(x[cur], y[cur])] = cur;
		for (int d = 0; d < 4; d++) {
			auto p = make_pair(x[cur] + dx[d], y[cur] + dy[d]);
			if (r.count(p)) v[r[p]]++, v[cur]++;
		}
		
		if (t[i] == '1') {
			for (int j = 0, k = cur; j < n; j++, k++) {
				if (k == n) k = 0;
				cnt[j] += v[k];
			}
		}
	}
	
	for (int i = 0; i < n; i++) {
		printf("%d\n", cnt[i]);
	}
	
	return 0;
}
