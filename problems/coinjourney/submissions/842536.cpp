#include <bits/stdc++.h>
using namespace std;
#define int long long 

int n, q;
vector<int> arr;

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> n >> q;
	arr.resize(n);
	cin >> arr[0];
	for (int i = 1; i < n; i++) {
		cin >> arr[i];
		arr[i] += arr[i-1];
	}		
	
	vector<int> mx(n, 0);
	mx[0] = arr[0];
	for (int i = 1; i < n; i++) {
		mx[i] = max(mx[i-1], arr[i]);
	}
	
	while (q--) {
		int tmp;
		cin >> tmp;
		int ans = -1;
		int lo = 0, hi = n-1;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;
			if (mx[mid] >= tmp) {
				ans = mid + 1;
				hi = mid - 1;
			} else lo = mid + 1;
		}
		cout << ans << '\n';
	}
}