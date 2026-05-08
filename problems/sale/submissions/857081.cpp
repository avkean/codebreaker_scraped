#include <bits/stdc++.h>
using namespace std;
#define int long long 

int n, a, b;

bool comp(pair<int, int> a, pair<int, int> b) {
	return a.first-a.second < b.first-b.second;
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> n >> a >> b;
	vector<pair<int, int>> arr(n);
	for (int i = 0; i < n; i++) cin >> arr[i].first >> arr[i].second;
	
	sort(arr.begin(), arr.end(), comp);
	vector<int> pre(n+1, LLONG_MAX), suf(n+2, LLONG_MAX);
	
	priority_queue<int> pq;
	int sum = 0;
	for (int i = 0; i < n; i++) {
		pq.push(arr[i].first);
		sum += arr[i].first;
		if ((int)pq.size() > a) {
			sum -= pq.top();
			pq.pop();
		}
		if ((int)pq.size() == a) pre[i+1] = sum;
	} if (a==0) pre[0] = 0;
	
	while (!pq.empty()) pq.pop();
	
	sum = 0;
	for (int i = n-1; i >= 0; i--) {
		pq.push(arr[i].second);
		sum += arr[i].second;
		if ((int)pq.size() > b) {
			sum -= pq.top();
			pq.pop();
		}
		if ((int)pq.size() == b) suf[i+1] = sum;
	} if (b==0) suf[n+1] = 0;

	int ans = LLONG_MAX;
	for (int i = 0; i <= n; i++) {
		if (pre[i] == LLONG_MAX) continue;
		if (suf[i+1] == LLONG_MAX) continue;
		ans = min(ans, pre[i]+suf[i+1]);
	}
	
	cout << ans << '\n';
}