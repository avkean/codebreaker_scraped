#include <bits/stdc++.h>
using namespace std;

vector<int> b, c;
vector<int> prv, nex;
vector<int> st, lazy;
vector<long long> pre, cross, color;
int n, v;

inline long long calc(long long x, long long y) {
	return x + v * y * y;
}

inline long long intersect(pair<long long, long long> l1, pair<long long, long long> l2) { //j, i
	if (l2.second == l1.second) return 1e9;
	return (l1.first - l2.first + v * (l1.second * l1.second - l2.second * l2.second) - 1) / (2 * v * (l2.second - l1.second)) + 1;
}

pair<int, long long> query(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y) {
		return make_pair(st[p], color[p] + lazy[p]);
	}
	else if (x > r || y < l) return make_pair(-1, -1);
	else {
		int mid = (l+r)/2;
		pair<int, long long> p1 = query(2*p, l, mid, x, y);
		pair<int, long long> p2 = query(2*p+1, mid+1, r, x, y);
		if (p1.first == -1) return p2;
		else if (p2.first == -1) return p1;
		else {
			if (calc(-pre[p1.first], p1.second) >= calc(-pre[p2.first], p2.second)) return p1;
			else return p2;
		}
	}
}

void update(int p, int l, int r, int x, int y, int val) {
	if (l >= x && r <= y) {
		lazy[p] += val;
		if (lazy[p] >= cross[p]) { //propagate
			int mid = (l+r)/2;
			lazy[2*p] += lazy[p];
			lazy[2*p+1] += lazy[p];
			lazy[p] = 0;
			update(2*p, l, mid, x, y, 0);
			update(2*p+1, mid+1, r, x, y, 0);
			cross[p] = min(cross[2*p] - lazy[2*p], cross[2*p+1] - lazy[2*p+1]);
			long long k = intersect(make_pair(-pre[st[2*p+1]], color[2*p+1] + lazy[2*p+1]), make_pair(-pre[st[2*p]], color[2*p] + lazy[2*p]));
			if (k > 0) cross[p] = min(cross[p], k);
			if (calc(-pre[st[2*p+1]], color[2*p+1] + lazy[2*p+1]) <= calc(-pre[st[2*p]], color[2*p] + lazy[2*p])) {
				st[p] = st[2*p];
				color[p] = color[2*p] + lazy[2*p];
			}
			else {
				st[p] = st[2*p+1];
				color[p] = color[2*p+1] + lazy[2*p+1];
			}
		}
	}
	else if (r < x || l > y) return;
	else {
		int mid = (l+r)/2;
		lazy[2*p] += lazy[p];
		lazy[2*p+1] += lazy[p];
		lazy[p] = 0;
		update(2*p, l, mid, x, y, val);
		update(2*p+1, mid+1, r, x, y, val);
		cross[p] = min(cross[2*p] - lazy[2*p], cross[2*p+1] - lazy[2*p+1]);
		long long k = intersect(make_pair(-pre[st[2*p+1]], color[2*p+1] + lazy[2*p+1]), make_pair(-pre[st[2*p]], color[2*p] + lazy[2*p]));
		if (k > 0) cross[p] = min(cross[p], k);
		if (calc(-pre[st[2*p+1]], color[2*p+1] + lazy[2*p+1]) <= calc(-pre[st[2*p]], color[2*p] + lazy[2*p])) {
			st[p] = st[2*p];
			color[p] = color[2*p] + lazy[2*p];
		}
		else {
			st[p] = st[2*p+1];
			color[p] = color[2*p+1] + lazy[2*p+1];
		}
	}
}

void build(int p, int l, int r) {
	if (l == r) {
		st[p] = l;
		color[p] = 0;
		lazy[p] = 0;
		cross[p] = 1e9;
	}
	else {
		int mid = (l+r)/2;
		build(2*p, l, mid);
		build(2*p+1, mid+1, r);
		cross[p] = min(cross[2*p] - lazy[2*p], cross[2*p+1] - lazy[2*p+1]);
		long long k = intersect(make_pair(-pre[st[2*p+1]], color[2*p+1] + lazy[2*p+1]), make_pair(-pre[st[2*p]], color[2*p] + lazy[2*p]));
		if (k > 0) cross[p] = min(cross[p], k);
		if (calc(-pre[st[2*p+1]], color[2*p+1] + lazy[2*p+1]) <= calc(-pre[st[2*p]], color[2*p] + lazy[2*p])) {
			st[p] = st[2*p];
			color[p] = color[2*p] + lazy[2*p];
		}
		else {
			st[p] = st[2*p+1];
			color[p] = color[2*p+1] + lazy[2*p+1];
		}
	}
}

long long solve() {
	vector<int> last;
	pre.clear(); prv.clear(); nex.clear(); st.clear(); lazy.clear(); cross.clear(); color.clear();
	st.resize(4*n+5, 0); cross.resize(4*n+5, 1e9); lazy.resize(4*n+5, 0); color.resize(4*n+5, 0);
	pre.resize(n+1, 0LL); prv.resize(n); nex.resize(n, n); last.resize(n+1, -1);
	long long ans = -101234567890123456LL;
	
	for (int i = 0; i < n; i++) {
		pre[i+1] = pre[i] + b[i];
		prv[i] = last[c[i]];
		if (prv[i] != -1) nex[prv[i]] = i;
		last[c[i]] = i;
	}
	
	build(1, 0, n-1);
	
	for (int i = 0; i < n; i++) {
		update(1, 0, n-1, prv[i] + 1, i, 1);
		pair<int, long long> index = query(1, 0, n-1, 0, i);
		ans = max(ans, pre[i+1] + calc(-pre[index.first], index.second));
		//printf("%d %d %lld %lld\n", index.first, i, index.second, pre[i+1] + calc(-pre[index.first], index.second));
	}
	
	return ans;
}

int main() {
	scanf("%d %d", &n, &v);
	b.resize(n); c.resize(n);
	for (int i = 0; i < n; i++) {
		scanf("%d %d", &c[i], &b[i]);
		//c[i] = (rand() % n) + 1;
		//b[i] = (rand() % 1000000000) - (rand() % 1600000000);
	}
	printf("%lld\n", solve());
	return 0;
}