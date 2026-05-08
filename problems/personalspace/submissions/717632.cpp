#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>

const int inf = LLONG_MAX / 20;
const int MAX = 1e6;

int n, d;
pi xr[MAX];

bool check(int mid) {
	int dp[n];
	int index = 0, mx = 0;

	for (int i = 0; i < n; i++) {
		while (index < i && xr[index].first <= xr[i].first - mid) {
			mx = max(dp[index], mx);
			index++;
		}

		dp[i] = xr[i].second + mx;
	}

	for (int i = 0; i < n; i++) {
		if (dp[i] >= d) {
			return true;
		}
	}
	
	return false; 
}

int32_t main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> d;
	
	int sum = 0, maxint = 0; 
    for (int i = 0; i < n; i++) cin >> xr[i].first;
    for (int i = 0; i < n; i++) {
		cin >> xr[i].second;
		sum += xr[i].second;
		maxint = max(maxint, xr[i].second);
	}
	
	sort(xr, xr + n);
	
	if(sum < d) {
		cout << -2;
		exit(0); 
	}
	
	if(maxint >= d) {
		cout <<-1;
		exit(0);
	}
	
	int l = 0, r = 1000000000, ans;
    while (l <= r) {
        int mid = (l + r) / 2;

        if(check(mid)) {
			l = mid + 1; 
			ans = mid;
		}
		
        else {
			r = mid - 1;
		}
    }
    
	cout << ans;
}