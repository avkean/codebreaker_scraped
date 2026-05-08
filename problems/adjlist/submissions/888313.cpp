#include <bits/stdc++.h>
using namespace std;
int main() {
	int n, e;
	cin >> n >> e;
    vector<vector<int>> ad(n + 1);
    for (int i = 0; i < e; i++) {
		int a, b;
		cin >> a >> b;
		
		ad[a].push_back(b);
		ad[b].push_back(a);
	}
    for (int i = 1; i <= n; i++) {
        
		for (int j = 0; j < ad[i].size(); j++) {
			if (j > 0) cout << " ";
			
			cout << ad[i][j];
		}
		
		cout << "\n";
	}

	return 0;
}