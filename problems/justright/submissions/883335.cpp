#include <bits/stdc++.h>
using namespace std;
#define int long long


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int n,k; cin >> n >> k; int sum = 0;
	vector<int> v(n);
	for (int i = 0; i < n; i++) {
		cin >> v[i];
		sum += v[i];
	}
	int kk = ((n*n)+n)/2 - k + 1;
	int lower = -1; int higher = sum+1;
	while (lower < higher-1) {
		int mid = (lower+higher)/2;
		int left = 0; int right = 0; int ssum = 0; int add = v[0];
		while (right != n) {
			while (add > mid && left <= right) {
				add -= v[left];
				left++;
			}
			ssum += (right-left+1);
			right++;
			add += v[right];
		}
		if (ssum >= kk) {
			higher = mid;
		} else {
			lower = mid;
		}
	}
	cout << higher;
} 