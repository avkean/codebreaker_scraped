#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 400005, B = 2021;

int cnt, fa[N], a[N];

int dep[N], nxt[N];

vector <int> V[N];
vector <LL> F[N];
vector <int> G[N];
vector <LL> H[N];

void add(int x, int y) {
	++cnt;
	fa[cnt] = x;
	dep[cnt] = dep[x] + 1;
	a[cnt] = y;
	
	if (dep[cnt] % B != 0) return ;
	
	x = cnt;
	y = x;
	for (int i = 0; i < B; i++) {
		V[x].push_back(a[y]);
		y = fa[y];
	}
	nxt[x] = y;
	
	V[x].push_back(1000001);
	sort(V[x].begin(), V[x].end());
	V[x].erase(unique(V[x].begin(), V[x].end()), V[x].end());
	
	int sz = (int)V[x].size();
	for (int i = 0; i < sz; i++) {
		F[x].push_back(0LL);
		G[x].push_back(0);
		H[x].push_back(0LL);
	}
	
	y = x;
	for (int i = 0; i < B; i++) {
		int pos = upper_bound(V[x].begin(), V[x].end(), a[y]) - V[x].begin();
		G[x][pos]++;
		for (int j = pos; j < sz; j++) {
			F[x][j] += a[y];
			H[x][j] += F[x][j];
		}
		y = fa[y];
	}
	
	for (int i = 1; i < sz; i++) {
		G[x][i] += G[x][i - 1];
	}
}

LL query(int x, int y) {
	LL ans = 0, sum = 0;
	while (dep[x] % B != 0) {
		if (a[x] < y) sum += a[x], ans += sum;
		x = fa[x];
	}
	while (x) {
		int pos = lower_bound(V[x].begin(), V[x].end(), y) - V[x].begin();
		ans += sum * G[x][pos] + H[x][pos];
		sum += F[x][pos];
		x = nxt[x];
	}
	return ans;
}

inline void read(int &x) {
	x = 0; char ch = getchar();
	while (!isdigit(ch)) ch = getchar();
	while (isdigit(ch)) x = x * 10 + ch - 48, ch = getchar();
}

int main() {
	int Q;
	read(Q);
	while (Q--) {
		int op, x, y;
		read(op), read(x), read(y);
		if (op == 1) {
			add(x, y);
		} else {
			printf("%lld\n", query(x, y));
		}
	}
	return 0;
}
