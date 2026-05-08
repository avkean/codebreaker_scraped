#include <bits/stdc++.h>

using namespace std;
int main() {
	int e, n; cin >> n >> e;
	vector<vector<int>> matr(n, vector<int>(n, 0));
	
	for (int i = 0; i < e; ++i) {
		int a, b;
		cin >> a >> b;
		// adjust for 0-indexing
		matr[a - 1][b - 1] = 1;
		matr[b - 1][a - 1] = 1;
	}

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			cout << matr[i][j];
		}
		cout << "\n";
	}
	return 0;
}	