#include<bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	int n,d;
	cin >> n >> d;
	vector<int> v(n);
	cin >> v[0];
	vector<int> LIS(n); // LIS 1 to i
	vector<int> bucket;
	bucket.push_back(v[0]);
	LIS[0] = 1;

	for (int i=1;i<n;i++){
		cin >> v[i];
		auto it = lower_bound(bucket.begin(), bucket.end(), v[i]);
		if (v[i] > bucket.back()){
			bucket.push_back(v[i]);
		} else {
			int pos = it - bucket.begin();
			bucket[pos] = v[i];
		}
		LIS[i] = it - bucket.begin() + 1; // ending at i -> + 1
		
	}
	bucket.clear();
	vector<int> rLIS(n);

	for (int i=n-1;i>=0;i--){
		int val = -v[i];
		auto it = lower_bound(bucket.begin(), bucket.end(), val);
		if (it == bucket.end()){
			bucket.push_back(val);
		} else {
			int pos = it - bucket.begin();
			bucket[pos] = val;
		}
		rLIS[i] = it - bucket.begin() + 1;
	}
	
	bucket.clear();
	int ans = rLIS[0];
	for (int i=0;i<n-1;i++){
		auto it = lower_bound(bucket.begin(), bucket.end(), v[i]);
		if (it == bucket.end()) bucket.push_back(v[i]);
		else *it = v[i];
		
		int lim = v[i+1] + d;
		int prefix_len = lower_bound(bucket.begin(), bucket.end(), lim) - bucket.begin();
		ans = max(rLIS[i+1] + prefix_len, ans);
	}
	cout << ans;
	
	return 0;
}
