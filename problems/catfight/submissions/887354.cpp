#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, P; cin >> N >> P;
	int arr[N];
	for (int i = 0; i < N; i++) {
		cin >> arr[i];
	}
	int l = 0; int r = 1; 
	int curSum = arr[0]; 
	int maxLen = 0;
	for (int i = 0; i < N; i++) {
		while (curSum < P) {
			curSum += arr[r];
			r++;
		}
		r--;
		curSum -= arr[r];
		int len = r - l;
		if (len > maxLen) {
			maxLen = len;
		}
		curSum -= arr[l];
		l++;
	}
	cout << maxLen;
	return 0;
}
