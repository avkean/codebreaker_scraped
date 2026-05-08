#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 2005;
ll amt[MAXN][MAXN], opos[MAXN], val[MAXN];
int p[MAXN], rnk[MAXN], wd[MAXN];
ll cdiv(ll a, ll b){
	return (a + b - 1) / b;
}
ll asum(ll x){
	return (x * (x + 1)) >> 1;
}
int root(int x){
	if (p[x] == -1) return x;
	else return p[x] = root(p[x]);
}
void join(int a, int b, int h){
	int ra = root(a), rb = root(b);
	if (ra == rb) return;
	if (rnk[ra] > rnk[rb]) swap(ra, rb);
	p[ra] = rb;
	if (rnk[ra] == rnk[rb]) rnk[rb]++;
	val[rb] = val[ra] + val[rb] - amt[h][wd[ra]] - amt[h][wd[rb]] + amt[h][wd[ra] + wd[rb]];
	wd[rb] += wd[ra];
}
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int rows, cols, areq; cin >> rows >> cols >> areq;
	for (int r = 1; r <= rows; r++)
		for (int c = 1; c <= cols; c++)
			amt[r][c] = amt[r - 1][c] + asum(max(0ll, c - cdiv(areq, r) + 1));
	ll ans = 0;
	for (int r = 1; r <= rows; r++){
		vector<pair<int, int>> ov(cols);
		for (int c = 1; c <= cols; c++){
			int x; cin >> x;
			if (x == 1) opos[c] = r;
			ov[c - 1] = {opos[c], c};
		}
		sort(ov.begin(), ov.end());
		vector<bool> in(cols + 2, 0);
		for (int c = 1; c <= cols; c++){
			p[c] = -1; rnk[c] = 0; wd[c] = 1; val[c] = amt[r - opos[c]][1];
		}
		for (auto [op, c] : ov){
			in[c] = 1;
			if (in[c - 1]) join(c - 1, c, r - op);
			if (in[c + 1]) join(c, c + 1, r - op);
		}
		ans += val[root(1)];
	}
	cout << ans;
}