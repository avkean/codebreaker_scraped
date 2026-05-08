#include <bits/stdc++.h>

using namespace std;
#define int long long

int32_t main () {
	int N, m;
	cin >> N >> m;
	
	int k[m];
	for (int i = 0; i < m; i++) {
		cin >> k[i];
	}
	
	int boxes = 0;
	int schools = 0;
	sort(k, k + m);
	while (schools + 1 <= m && boxes + k[schools] <= N) {
		boxes += k[schools];
		schools += 1;
	}
	
	cout << schools;
	return 0;
}