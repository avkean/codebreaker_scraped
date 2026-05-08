#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	int n; cin >> n;
	int k; cin >> k;
	deque<pair<int,int>> x;
	int total = 0;
	while (n--) {
		int t; cin >> t;
		if (t==1) {
			int a,b; cin >> a >> b;
			x.push_back({a,b});
			total += b;
		}
		else {
			int a; cin >> a;
			while (x.size()&&x[0].first+k < a) {
				total -= x[0].second;
				x.pop_front();
			}
			cout << total << endl;
		}
	}
}