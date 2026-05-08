#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ull = unsigned ll;
using ld = long double;

#define int ll
#define uint ull

using ii = pair<int, int>;
using iii = pair<int, ii>;
#pragma GCC optimize("O3")

constexpr int MAXN = 1'000'000 + 5;
constexpr int INF = 1e18 + 5;

int val[MAXN];
vector<int> indices[MAXN];
int h[MAXN];
int N;

struct UFDS {
	
	void setRisen(int x) {
		int p = find(x);
		if (!risen[p]) numRisen++;
		risen.set(p);
	}
	
	int find(int x) {
		return pa[x] = (pa[x] == x ? x : find(pa[x]));
	}
	
	void un(int a, int b) {
		int p1 = find(a), p2 = find(b);
		if (p1 == p2) return;
		if (rank[p1] < rank[p2]) {
			pa[p1] = p2;
			if (risen[p1] && risen[p2]) {
				numRisen--;
			}
			risen.set(p2, risen[p2] | risen[p1]);
		}
		else {
			pa[p2] = p1;
			if (rank[p1] == rank[p2]) rank[p1]++;
			if (risen[p1] && risen[p2]) {
				numRisen--;
			}
			risen.set(p1, risen[p2] | risen[p1]);
		}
	}
	
	array<int, MAXN> pa;
	array<int, MAXN> rank{};
	bitset<MAXN> risen{};
	int numRisen = 0;
	
	UFDS() {
		for (int i = 0; i < MAXN; ++i) pa[i] = i;
	};
};

UFDS ufds{};
signed main() {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

	int H, W; cin >> H >> W;
	int N = H * W;
	vector<int> disc;
	for (int i = 0; i < N; ++i) { cin >> h[i]; disc.emplace_back(h[i]); }
	sort(disc.begin(), disc.end());
	unique(disc.begin(), disc.end());
	for (int x : disc) {
		int nw = lower_bound(disc.begin(), disc.end(), x) - disc.begin();
		val[nw] = x;
	}
	
	for (int i = 0; i < N; ++i) {
		int nw = lower_bound(disc.begin(), disc.end(), h[i]) - disc.begin();
		val[nw] = h[i];
		indices[nw].emplace_back(i);
		h[i] = nw;
	}

	int mx = -1;
	for (int i = MAXN-1; i >= 0; --i) {
		for (int j : indices[i]) {
			ufds.setRisen(j);
			if ((j % W != 0) && ufds.risen[j-1]) ufds.un(j, j-1);
			if ((j % W != W-1) && ufds.risen[j+1]) ufds.un(j, j+1);
			if (j >= W && ufds.risen[j-W]) ufds.un(j, j-W);
			if (j+W < N && ufds.risen[j+W]) ufds.un(j, j+W);
		}
		mx = max(mx, ufds.numRisen);
	}
	
	cout << mx;
}
