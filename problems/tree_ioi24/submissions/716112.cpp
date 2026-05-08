//#include "tree.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int,int>;
using pll = pair<ll,ll>;
#define REP(i,a,b) for(int i=a;i<b;i++)
#define sz(v) int(v.size())
#define all(v) begin(v), end(v)

vector<long long> a, b;

void init(std::vector<int> P, std::vector<int> W) {
	int N = sz(P);
	a.resize(N+1);
	b.resize(N+1);

	vector<ii> sortW(N);
	for(int i=0;i<N;i++)
		sortW[i] = {W[i], i};
	sort(all(sortW),greater<ii>());

	vector<vector<int>> child(N);
	for(int i=1;i<N;i++)
		child[P[i]].push_back(i);

	vector<int> par(N);
	iota(all(par),0);
	auto head = [&par](auto &head, int x) -> int {
		if(par[x] == x)
			return x;
		return par[x] = head(head, par[x]);
	};

	vector<int> last(N,1e6 + 5), leaf(N,1), real(N,0);

	auto add = [](int life, int leaf, int real) {
		a[0] += 1LL * real * life + 1LL * life * leaf;
		a[leaf] -= 1LL * life * leaf;
		b[0] -= life;
		b[leaf] += life;
	};

	for(auto [w, i]: sortW) {
		int dir = head(head, i);
		add(last[dir]-w,leaf[dir],real[dir]);
		for(auto j: child[i]) {
			add(last[j]-w,leaf[j],real[j]);
			par[j] = i;
			leaf[dir] += leaf[j];
			real[dir] += real[j];
		}
		last[dir] = w;
		if(child[i].size())
			leaf[dir] -= 1;
		else
			real[dir] += 1;
	}
	add(last[0],leaf[0],real[0]);

	for(int i=0;i<N;i++)
		a[i+1] += a[i], b[i+1] += b[i];
}

long long query(int L, int R) {
	int n = (int)a.size() - 1;
	int k = min(R / L, n);
	return a[k] * L + b[k] * R;
}