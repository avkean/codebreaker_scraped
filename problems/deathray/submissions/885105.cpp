#include <bits/stdc++.h>
using namespace std;

int main () {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, q, i;
	long long x, total_damage, fainted, cur;
	cin >> n >> q;
	priority_queue<long long, vector<long long>, greater<long long>> pq;
	for (i = 0; i < n; i++) {
		cin >> x;
		pq.push(x);
	}
	total_damage = 0;
	fainted = 0;
	while (q--) {
		char c;
		long long y;
		cin >> c >> y;
		if (c == 'A') {
			total_damage += y;
		}
		while (!pq.empty() && pq.top() <= total_damage) {
			pq.pop();
			fainted++;
		}
		if (c == 'B') {
			if (!pq.empty()) {
				cur = pq.top();
				pq.pop();
				cur += y;
				pq.push(cur);
			}
		}
	}
	cout << fainted << "\n";
	return 0;
}