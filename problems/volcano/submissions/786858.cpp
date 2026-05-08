#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

struct dsu{
	int n;
	vector<int> par, rank;
	dsu(int n) : n(n), par(n, -1), rank(n, 1){}

	int find(int i){
		return (par[i] == -1 ? i : par[i] = find(par[i]));
	}

	bool unite(int a, int b){
		a = find(a);
		b = find(b);
		if (a == b){
			return false;
		}
		if (rank[a] >= rank[b]){
			rank[a] += rank[b];
			par[b] = a;
		}
		else{
			rank[b] += rank[a];
			par[a] = b;
		}
		return true;
	}
};

bool inside(i64 x1, i64 y1, i64 x2, i64 y2, i64 h2){
	return max(abs(x1 - x2), abs(y1 - y2)) <= h2 + 1;
}

bool intersect(i64 x1, i64 y1, i64 h1, i64 x2, i64 y2, i64 h2){
	return inside(x1 + h1, y1 + h1, x2, y2, h2) ||
		   inside(x1 - h1, y1 + h1, x2, y2, h2) ||
		   inside(x1 + h1, y1 - h1, x2, y2, h2) ||
		   inside(x1 - h1, y1 - h1, x2, y2, h2);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

	i64 res = 0;
	int tt;
	cin >> tt;
	while (tt--){
		i64 l, n;
		cin >> l >> n;
		vector<i64> r(n), c(n), h(n);
		for (int i = 0; i < n; i++){
			cin >> r[i] >> c[i] >> h[i];
		}
		dsu d(n);
		i64 ans = n;
		for (int i = 0; i < n; i++){
			for (int j = i + 1; j < n; j++){
				if (intersect(r[i], c[i], h[i], r[j], c[j], h[j]) ||
				    intersect(r[j], c[j], h[j], r[i], c[i], h[i])){
					ans -= d.unite(i, j);
				}
			}
		}
		res += ans;
	}
	cout << res << '\n';
}

