#include <bits/stdc++.h>
using namespace std;

int N;
int cnt = 0;
const int MAX = 2e5 + 5;
const int LOG = 18;

vector<int> L(MAX), R(MAX), depth(MAX);
vector<vector<int>> children(MAX), layers(MAX), pa(MAX, vector<int>(LOG));

void dfs(int n) {
    L[n] = cnt++;
    layers[depth[n]].push_back(L[n]);
    for (int adj: children[n]) {
        depth[adj] = depth[n] + 1;
        dfs(adj);
    }
    R[n] = cnt - 1;
}

void init(int _N, int P[]) {
    N = _N;
    for (int i = 1; i < N; i++) {
        children[P[i]].push_back(i);
        pa[i][0] = P[i];
    }

    for (int j = 1; j < LOG; j++) {
        for (int i = 1; i < N; i++) {
            if (pa[i][j - 1] == -1) continue;
            pa[i][j] = pa[pa[i][j - 1]][j - 1];
        }
    }

    layers[0].push_back(0);
    dfs(0);

    for (int i = 0; i < N; i++) {
		if (layers[i].size() > 1) sort(layers[i].begin(), layers[i].end());
		else break;
	}
}

int count_cousins(int _X, int K) {
	int X = _X;
    for (int j = 0; j < LOG; j++) {
        if (K & (1 << j)) {
            X = pa[X][j];
        }
    }
    return (int) (upper_bound(layers[depth[_X]].begin(), layers[depth[_X]].end(), R[X]) - lower_bound(layers[depth[_X]].begin(), layers[depth[_X]].end(), L[X])) - 1;
}
