#include <bits/stdc++.h>
using namespace std;

#define int long long

struct node {
	int s, e, m, val, lazy;
	node *l, *r;
	node (int S, int E) :
		s(S), e(E), m((S+E)/2), val(0), lazy(0) {
			if (s != e) {
				l = new node(s, m);
				r = new node(m+1, e);}}
	void prop() {
		l->val += lazy*(m-s+1);
		l->lazy += lazy;
		r->val += lazy*(e-m);
		r->lazy += lazy;
		lazy = 0;}
	void up(int x, int y, int k) {
		if (x > y) swap(x, y);
		if (x <= s && e <= y) {
			val += k*(e-s+1);
			lazy += k;
			return;}
		else if (x > e || y < s) return;
		prop();
		l->up(x, y, k);
		r->up(x, y, k);
		val = l->val+r->val;}
	int q(int x) {
		if (s == e) return val;
		prop();
		if (x > m) return r->q(x);
		else return l->q(x);}
}*tree;

vector<int> v[271828];
int z[271828];
int p[271828];
int o[271828];
int h[271828];
int r[271828];
int ro[271828];
int counter = 0;

#define ii pair<int, int>
#define iii pair<int, ii>
#define f first
#define s second

void dfs(int x) {
	z[x] = 1;
	if (v[x].size() >= 2 && v[x][0] == p[x]) swap(v[x][0], v[x][1]);
	for (int &k: v[x]) {
		if (k == p[x]) continue;
		p[k] = x;
		dfs(k);
		z[x] += z[k];
		if (z[k] > z[v[x][0]]) swap(k, v[x][0]);}}

void root(int x) {
	o[x] = counter++;
	ro[o[x]] = x;
	for (int k: v[x]) {
		if (k == p[x]) continue;
		if (k == v[x][0]) h[k] = h[x];
		else h[k] = k;
		root(k);}}

void hld_up(int x, int k) {
	int temp = 0;
	while (x != -1) {
		if (temp++ > 20) break;
		tree->up(o[h[x]], o[x], k);
		x = p[h[x]];}
}

int32_t main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int N, M;
	cin >> N >> M;
	int A[N];
	for (int i = 0; i < N; i++) cin >> A[i];
	iii E[M];
	for (int i = 0; i < M; i++) cin >> E[i].s.f >> E[i].s.s >> E[i].f;
	sort(E, E+M);
	int ufds[N];
	for (int i = 0; i < N; i++) ufds[i] = i;
	vector<iii> e;
	for (iii p: E) {
		int a = p.s.f;
		int b = p.s.s;
		int da = 0, db = 0;
		while (ufds[a] != a) {
			a = ufds[a];
			da++;}
		while (ufds[b] != b) {
			b = ufds[b];
			db++;}
		if (a == b) continue;
		e.push_back(p);
		if (da > db) ufds[b] = a;
		else ufds[a] = b;}
	for (int i = 0; i < N; i++) ufds[i] = i;
	int ufdsv[N];
	for (int i = 0; i < N; i++) ufdsv[i] = i;
	memset(r, 0, sizeof(r));
	memset(p, -1, sizeof(p));
	int ord = N;
	for (iii p: e) {
		int a = p.s.f;
		int b = p.s.s;
		int da = 0, db = 0;
		while (ufds[a] != a) {
			a = ufds[a];
			da++;}
		while (ufds[b] != b) {
			b = ufds[b];
			db++;}
		v[ord].push_back(ufdsv[a]);
		v[ord].push_back(ufdsv[b]);
		v[ufdsv[a]].push_back(ord);
		v[ufdsv[b]].push_back(ord);
		if (da > db) {
			ufds[b] = a;
			ufdsv[a] = ord;}
		else {
			ufds[a] = b;
			ufdsv[b] = ord;}
		r[ord++] = p.f;}
	tree = new node(0, 271828);
	h[--ord] = ord;
	p[ord] = -1;
	dfs(ord);
	root(ord);
	for (int i = 0; i < N; i++) {
		hld_up(i, A[i]);}
	int Q;
	cin >> Q;
	while (Q-- > 0) {
		int S, P, K;
		cin >> S >> P >> K;
		hld_up(S, P);
		int x = S;
		if (tree->q(o[x]) >= K) {
			cout << 0 << "\n";
			continue;}
		int temp = 0;
		while (true) {
			if (temp++ > 20) break;
			if (tree->q(o[h[x]]) >= K) break;
			x = p[h[x]];
			if (x == -1) break;}
		if (x == -1) {
			cout << -1 << "\n";
			continue;}
		int lo = o[h[x]];
		int hi = o[x];
		int mid;
		temp = 0;
		while (true) {
			if (temp++ > 20) break;
			mid = (lo+hi)/2;
			if (tree->q(mid) < K) hi = mid-1;
			else if (tree->q(mid+1) >= K) lo = mid+1;
			else break;}
		cout << r[ro[mid]] << "\n";}
	return 0;}