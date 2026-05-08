#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
	int n, t, k; cin >> n >> t >> k;
	vector<int> customers(n);
	for (int i = 0; i < n; i++) {
		cin >> customers[i];
	}
	
	set<int> candidates;
	
	for (int time : customers) {
		int start1 = time - k + 1;
		if (start1 >= 1) {
			candidates.insert(start1);
		}
		
		if (time <= t - k + 1) {
			candidates.insert(time);
		}
	}
	candidates.insert(1);
	
	int max_customers = 0;
	
	for (int start : candidates) {
		int end = start + k - 1;
		int count = 0;
		
		for (int time : customers) {
			if (time >= start && time <= end) {
				count++;
			}
		}
		
		max_customers = max(max_customers, count);
	}
	
	cout << max_customers << endl;
	
	return 0;
}