#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, k;
vector<int> a;
int bsta(int m) {
	int count = 0;
	for (int i=0; i<(m % n); i++) {
		count += min(a[i], (m / n) + 1);
	}
	for (int i=(m % n); i<n; i++) {
		count += min(a[i], (m / n));
	}
	return count;
}

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	cin >> n >> k;
	
	for (int i=0; i<n; i++) {
		int input;
		cin >> input;
		a.push_back(input);
	}
	
	int low = 0;
	int high = LONG_LONG_MAX;
	while (high - low > 1) {
		int mid = (high - low) / 2 + low;
		if (bsta(mid) >= k) {
			high = mid;
		}
		else {
			low = mid;
		}
	}
	for (int i=0; i<(high % n); i++) {
		cout << max(a[i] - (high / n) - 1, 0LL) << ' ';
	}
	
	for (int i=(high % n); i<n; i++) {
		cout << max(a[i] - (high / n), 0LL) << ' ';
	}
}
