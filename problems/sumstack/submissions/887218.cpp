#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	int q; cin >> q;
	int idx = 0;
	int sum = 0;
	int store[q];
	stack<int> s;
	while (q--) {
		int t; cin >> t;
		if (t==1) {
			int a; cin >> a;
			sum += a;
			store[idx] = sum;
			s.push(a);
			idx++;
		}
		else if (t==2) {
			idx--;
			sum -= s.top();
			s.pop();
		}
		else {
			int a; cin >> a;
			cout << store[a-1] << endl;
		}
	}
}